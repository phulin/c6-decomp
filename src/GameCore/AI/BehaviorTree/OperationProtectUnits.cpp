#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "RecycledIDContainer.hpp"
#include "Simulation/UnitPromotionChoice.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
bool protectionOwner(const Player::Instance& player) {
    const auto& config = player.game->GetConfiguration(player.id);
    return !config.IsHuman() && (config.IsMinor() || config.level == Simulation::Initialization::barbarian);
}

float protectionFraction(const OperationProtectUnitsData& fields) {
    const auto* percent = fields.ProtectPercent.Get();
    // Update's constant at 0x2f06164 is the rounded product, one ULP below 0.33f.
    return float(percent ? *percent : 33) * 0.01f;
}

bool needsHealing(const Unit::Instance& unit, float fraction) {
    return float(unit.health.damage) >= float(unit.health.max_damage) * fraction;
}

int protectionBombard(const Unit::Instance& unit, const Simulation::Initialization::StartingGrants& grants) {
    const auto& row = grants.types.at(unit.GetType());
    return Simulation::Stats::Unit{unit.health, unit.GetType(), row.domain, row.ranged, row.bombard,
                                   unit.hero_ranged_modifier}.GetBombardCombat();
}

void promoteInOperation(Player::Instance& player, Unit::Instance& unit, std::optional<int> horizon) {
    auto& xp = player.game->grants->GetExperience(unit);
    if (!xp.can_promote) return;
    const auto choice = Simulation::ChooseUnitPromotion(player, unit, horizon);
    if (choice == UnitPromotionTypes{-1}) return;

    auto& commands = *player.game->commands;
    Unit::Commands::Request command;
    Unit::Commands::Promote::MakeRequests(commands, int(choice), command);
    auto& state = *commands.worlds.formation;
    Simulation::UnitCommands::Actor actor{state.operations(unit), unit};
    actor.operations.Clear();
    Simulation::UnitCommands::Promotions promotions{xp, state.military(player.id).health,
        Context::Globals::GetParameters()->EXPERIENCE_PROMOTE_HEALED()};
    promotions.signals = player.game->signals.get();
    actor.promotions = &promotions;
    if (commands.CanStart(actor, command, false, nullptr)) commands.Start(actor, command);
    player.roster->manager.SetProcessedTurn(unit.GetID(), true);
}

void protectionMove(Unit::Operations::Manager& orders, PlotCoord location, int layer) {
    if (!orders.moves || !orders.moves->placement_rules)
        throw std::logic_error("operation protection needs formation placement");
    const auto& rules = *orders.moves->placement_rules;
    if (rules.GetFriendlyUnitsOfTypeCount(rules.occupants(location, layer), false))
        orders.Add(Unit::Operations::SwapUnits::MakeRequest(*orders.context.registry, location.x, location.y, 0));
    else
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, location.x, location.y, 0));
}

void protectionPillage(Unit::Instance& unit, Unit::Operations::Manager& orders) {
    using Unit::Operations::Pillage;
    const auto request = Pillage::MakeRequest(orders.context);
    if (request.runtime_id == -1 || !orders.CanStart(request)) return;
    const auto& world = dynamic_cast<const Pillage&>(*orders.FindHandler(request.runtime_id)).world;
    const auto& yields = world.build.yields;
    const auto& tile = yields.plots.at(yields.map.GetPlotIndex(unit.GetLocation()));
    const int district = tile.GetDistrictType(), improvement = tile.GetImprovementType();
    if (district != -1 ? world.CalculateDistrictPlunder(&unit, district) > 0
                       : improvement != -1 && world.CalculateImprovementPlunder(&unit, improvement) > 0)
        orders.Add(Pillage::MakeRequest(orders.context));
}
} // namespace


// Linux XP2 RVA 0x26f2f30
GameCore::AI::BehaviorTree::ACTION_STATE OperationProtectUnits::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f2f30: push   rbp
    0x26f2f31: push   r15
    0x26f2f33: push   r14
    0x26f2f35: push   r13
    0x26f2f37: push   r12
    0x26f2f39: push   rbx
    0x26f2f3a: sub    rsp,0x28
    0x26f2f3e: mov    rbx,rsi
    0x26f2f41: mov    rbp,rdi
    0x26f2f44: mov    rdi,rdx
    0x26f2f47: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f2f4c: mov    r14,rax
    0x26f2f4f: test   r14,r14
    0x26f2f52: je     26f2f77
    0x26f2f54: mov    rdi,rbp
    0x26f2f57: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f2f5c: test   rax,rax
    0x26f2f5f: je     26f2f81
    0x26f2f61: mov    rdi,rbp
    0x26f2f64: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f2f69: cvtsi2ss xmm0,DWORD PTR [rax]
    0x26f2f6d: mulss  xmm0,DWORD PTR [rip+0x70ac0f]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x26f2f75: jmp    26f2f89
    0x26f2f77: mov    eax,0x3
    0x26f2f7c: jmp    26f3115
    0x26f2f81: movss  xmm0,DWORD PTR [rip+0x8131db]        # 2f06164 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x84>
    0x26f2f89: movss  DWORD PTR [rsp+0xc],xmm0
    0x26f2f8f: mov    QWORD PTR [rsp+0x10],rbp
    0x26f2f94: mov    BYTE PTR [rbp+0x20],0x0
    0x26f2f98: mov    rdi,rbx
    0x26f2f9b: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26f2fa0: mov    QWORD PTR [rsp+0x20],rax
    0x26f2fa5: mov    rdi,r14
    0x26f2fa8: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f2fad: mov    rbp,rax
    0x26f2fb0: mov    rdi,r14
    0x26f2fb3: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f2fb8: mov    r13,rax
    0x26f2fbb: mov    eax,0x1
    0x26f2fc0: cmp    rbp,r13
    0x26f2fc3: je     26f3115
    0x26f2fc9: nop    DWORD PTR [rax+0x0]
    0x26f2fd0: mov    rdi,rbp
    0x26f2fd3: call   1f199b0 <GameCore::AI::Operation::OperationTeam::GetEndangeredMembers() const@plt>
    0x26f2fd8: mov    rdi,rax
    0x26f2fdb: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f2fe0: test   eax,eax
    0x26f2fe2: je     26f3000
    0x26f2fe4: mov    rax,QWORD PTR [rsp+0x10]
    0x26f2fe9: mov    BYTE PTR [rax+0x20],0x1
    0x26f2fed: jmp    26f3100
    0x26f2ff2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f3000: mov    rdi,rbp
    0x26f3003: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f3008: mov    r12,rax
    0x26f300b: mov    rdi,rbp
    0x26f300e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f3013: mov    r15,rax
    0x26f3016: cmp    r12,r15
    0x26f3019: je     26f3100
    0x26f301f: nop
    0x26f3020: mov    rdi,rbx
    0x26f3023: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f3028: mov    esi,DWORD PTR [r12]
    0x26f302c: mov    rdi,rax
    0x26f302f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f3034: mov    r14,rax
    0x26f3037: test   r14,r14
    0x26f303a: je     26f30f0
    0x26f3040: mov    rdi,r14
    0x26f3043: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f3048: test   al,al
    0x26f304a: jne    26f30f0
    0x26f3050: mov    rdi,r14
    0x26f3053: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3058: mov    rdi,rax
    0x26f305b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f3060: test   al,al
    0x26f3062: je     26f30f0
    0x26f3068: mov    rdi,r14
    0x26f306b: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26f3070: xorps  xmm0,xmm0
    0x26f3073: cvtsi2ss xmm0,eax
    0x26f3077: movss  DWORD PTR [rsp+0x1c],xmm0
    0x26f307d: mov    rdi,r14
    0x26f3080: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26f3085: xorps  xmm0,xmm0
    0x26f3088: cvtsi2ss xmm0,eax
    0x26f308c: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x26f3092: movss  xmm1,DWORD PTR [rsp+0x1c]
    0x26f3098: ucomiss xmm1,xmm0
    0x26f309b: jae    26f2fe4
    0x26f30a1: mov    rdi,r14
    0x26f30a4: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f30a9: cmp    eax,0x2
    0x26f30ac: jne    26f30f0
    0x26f30ae: mov    rdi,r14
    0x26f30b1: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f30b6: mov    esi,0x3
    0x26f30bb: mov    rdi,rax
    0x26f30be: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26f30c3: test   al,al
    0x26f30c5: jne    26f30f0
    0x26f30c7: mov    rdi,r14
    0x26f30ca: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f30cf: mov    rdi,rax
    0x26f30d2: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26f30d7: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f30dc: mov    esi,eax
    0x26f30de: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26f30e3: test   eax,eax
    0x26f30e5: jg     26f2fe4
    0x26f30eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f30f0: add    r12,0x4
    0x26f30f4: cmp    r15,r12
    0x26f30f7: jne    26f3020
    0x26f30fd: nop    DWORD PTR [rax]
    0x26f3100: add    rbp,0x118
    0x26f3107: cmp    rbp,r13
    0x26f310a: jne    26f2fd0
    0x26f3110: mov    eax,0x1
    0x26f3115: add    rsp,0x28
    0x26f3119: pop    rbx
    0x26f311a: pop    r12
    0x26f311c: pop    r13
    0x26f311e: pop    r14
    0x26f3120: pop    r15
    0x26f3122: pop    rbp
    0x26f3123: ret
    */
    using enum ACTION_STATE;
    const auto* operation = currentTree.GetOperation();
    if (!operation || !protectionOwner(owner)) return BT_FAILURE;
    auto& fields = data.get<OperationProtectUnitsData>();
    const float fraction = protectionFraction(fields);
    fields.EndangeredUnits = false;
    const auto& influence = owner.GetInfluenceMap();
    for (const auto& team : *operation) {
        if (!team.GetEndangeredMembers().empty()) {
            fields.EndangeredUnits = true;
            continue;
        }
        for (auto id : team) {
            const auto& roster = *owner.GetUnits();
            const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(roster.units, id);
            if (!unit || unit->operations.IsDelayedDeath() || !unit->GetLocation().IsValid()) continue;
            const auto key = unit->GetID();
            // Update tests exposed land units even on land. Execute also requires water.
            if (needsHealing(*unit, fraction) ||
                (roster.movement.units.at(key).GetDomain() == 2 &&
                 !roster.movement.GetFormation(key)->IncludesUnitOfClass(*owner.game->grants, 3) &&
                 influence.GetInfluence(unit->GetLocation()) > 0)) {
                fields.EndangeredUnits = true;
                break;
            }
        }
    }
    return BT_SUCCESS;
}

// XP2 pending 0x26f3130
const char * OperationProtectUnits::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f3130: mov    rdi,rcx
    0x26f3133: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f3130);
}

// Linux XP2 RVA 0x26f3140
void OperationProtectUnits::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f3140: push   rbp
    0x26f3141: push   r15
    0x26f3143: push   r14
    0x26f3145: push   r13
    0x26f3147: push   r12
    0x26f3149: push   rbx
    0x26f314a: sub    rsp,0x188
    0x26f3151: mov    r13,rcx
    0x26f3154: mov    rbx,rdi
    0x26f3157: mov    rdi,rsi
    0x26f315a: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f315f: mov    r15,rax
    0x26f3162: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f3167: mov    QWORD PTR [rsp+0xc0],rax
    0x26f316f: mov    rdi,r13
    0x26f3172: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26f3177: mov    r12,rax
    0x26f317a: mov    rdi,r15
    0x26f317d: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f3182: mov    QWORD PTR [rsp+0x100],rax
    0x26f318a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f318f: mov    rcx,QWORD PTR [rax]
    0x26f3192: mov    esi,0x52137a3f
    0x26f3197: mov    rdi,rax
    0x26f319a: call   QWORD PTR [rcx+0x48]
    0x26f319d: mov    QWORD PTR [rsp+0x18],rax
    0x26f31a2: mov    rdi,rbx
    0x26f31a5: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31aa: test   rax,rax
    0x26f31ad: je     26f31bc
    0x26f31af: mov    rdi,rbx
    0x26f31b2: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31b7: mov    r14d,DWORD PTR [rax]
    0x26f31ba: jmp    26f31c2
    0x26f31bc: mov    r14d,0x21
    0x26f31c2: lea    rbp,[rbx+0x10]
    0x26f31c6: mov    rdi,rbp
    0x26f31c9: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31ce: test   rax,rax
    0x26f31d1: je     26f31ec
    0x26f31d3: mov    rdi,rbp
    0x26f31d6: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31db: mov    eax,DWORD PTR [rax]
    0x26f31dd: mov    DWORD PTR [rsp+0x2c],eax
    0x26f31e1: cmp    BYTE PTR [rbx+0x20],0x0
    0x26f31e5: jne    26f31fe
    0x26f31e7: jmp    26f46be
    0x26f31ec: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x26f31f4: cmp    BYTE PTR [rbx+0x20],0x0
    0x26f31f8: je     26f46be
    0x26f31fe: mov    rdi,r15
    0x26f3201: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26f3206: mov    rbx,rax
    0x26f3209: mov    rdi,r15
    0x26f320c: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26f3211: mov    QWORD PTR [rsp+0x38],rbx
    0x26f3216: cmp    rbx,rax
    0x26f3219: je     26f46be
    0x26f321f: cvtsi2ss xmm0,r14d
    0x26f3224: mulss  xmm0,DWORD PTR [rip+0x70a958]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x26f322c: movss  DWORD PTR [rsp+0xcc],xmm0
    0x26f3235: mov    QWORD PTR [rsp+0x68],r15
    0x26f323a: mov    QWORD PTR [rsp+0xb8],r12
    0x26f3242: mov    QWORD PTR [rsp+0x128],rax
    0x26f324a: mov    QWORD PTR [rsp+0xd0],r13
    0x26f3252: mov    rbx,QWORD PTR [rsp+0x38]
    0x26f3257: mov    rdi,rbx
    0x26f325a: call   1ed6fa0 <GameCore::AI::Operation::OperationTeam::GetStrengthAdvantage() const@plt>
    0x26f325f: mov    rdi,rbx
    0x26f3262: call   1f199b0 <GameCore::AI::Operation::OperationTeam::GetEndangeredMembers() const@plt>
    0x26f3267: mov    rbx,rax
    0x26f326a: mov    rdi,rbx
    0x26f326d: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26f3272: mov    rbp,rax
    0x26f3275: mov    rdi,rbx
    0x26f3278: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26f327d: mov    r12,rax
    0x26f3280: cmp    rbp,r12
    0x26f3283: mov    r15d,DWORD PTR [rsp+0x2c]
    0x26f3288: jne    26f36e0
    0x26f328e: jmp    26f373e
    0x26f3293: mov    rdi,rbx
    0x26f3296: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26f329b: mov    rdi,rax
    0x26f329e: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x26f32a3: xor    r14d,r14d
    0x26f32a6: test   al,al
    0x26f32a8: je     26f32e8
    0x26f32aa: mov    rdi,rbx
    0x26f32ad: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26f32b2: xorps  xmm0,xmm0
    0x26f32b5: cvtsi2ss xmm0,eax
    0x26f32b9: movss  DWORD PTR [rsp+0x20],xmm0
    0x26f32bf: mov    rdi,rbx
    0x26f32c2: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26f32c7: xorps  xmm0,xmm0
    0x26f32ca: cvtsi2ss xmm0,eax
    0x26f32ce: mulss  xmm0,DWORD PTR [rsp+0xcc]
    0x26f32d7: movss  xmm1,DWORD PTR [rsp+0x20]
    0x26f32dd: ucomiss xmm1,xmm0
    0x26f32e0: jb     26f32e8
    0x26f32e2: mov    r14d,0x1
    0x26f32e8: mov    rdi,rbx
    0x26f32eb: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f32f0: mov    rdi,rax
    0x26f32f3: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26f32f8: test   al,al
    0x26f32fa: je     26f3329
    0x26f32fc: mov    rdi,rbx
    0x26f32ff: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3304: mov    r15,rax
    0x26f3307: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f330c: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f3311: mov    rdi,r15
    0x26f3314: mov    r15d,DWORD PTR [rsp+0x2c]
    0x26f3319: mov    rsi,rax
    0x26f331c: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f3321: test   al,al
    0x26f3323: jne    26f3735
    0x26f3329: mov    rdi,rbx
    0x26f332c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f3331: test   al,al
    0x26f3333: jne    26f3735
    0x26f3339: mov    QWORD PTR [rsp+0x20],r14
    0x26f333e: lea    r14,[rsp+0x160]
    0x26f3346: mov    rdi,r14
    0x26f3349: mov    rsi,rbx
    0x26f334c: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f3351: xor    esi,esi
    0x26f3353: lea    r13,[rsp+0x40]
    0x26f3358: mov    rdi,r13
    0x26f335b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3360: mov    rdi,r14
    0x26f3363: mov    rsi,r13
    0x26f3366: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f336b: test   al,al
    0x26f336d: je     26f3512
    0x26f3373: mov    rdi,rbx
    0x26f3376: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f337b: test   rax,rax
    0x26f337e: je     26f3512
    0x26f3384: mov    rdi,rbx
    0x26f3387: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f338c: mov    rcx,QWORD PTR [rax]
    0x26f338f: mov    rdi,rax
    0x26f3392: call   QWORD PTR [rcx+0x38]
    0x26f3395: mov    rdi,rax
    0x26f3398: call   1efa070 <GameCore::Map::Plot::CityAttributes::IsCity() const@plt>
    0x26f339d: test   al,al
    0x26f339f: mov    r13,QWORD PTR [rsp+0xd0]
    0x26f33a7: jne    26f3735
    0x26f33ad: mov    rdi,rbx
    0x26f33b0: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f33b5: mov    rdi,rax
    0x26f33b8: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26f33bd: mov    r15d,eax
    0x26f33c0: mov    rdi,rbx
    0x26f33c3: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f33c8: lea    r14,[rsp+0xf8]
    0x26f33d0: mov    rdi,r14
    0x26f33d3: mov    rsi,rax
    0x26f33d6: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f33db: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f33e0: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f33e5: lea    r14,[rsp+0x180]
    0x26f33ed: mov    rdi,r14
    0x26f33f0: mov    rsi,rax
    0x26f33f3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f33f8: sub    rsp,0x8
    0x26f33fc: movzx  r8d,r15b
    0x26f3400: mov    r15d,DWORD PTR [rsp+0x34]
    0x26f3405: mov    ecx,0x0
    0x26f340a: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3412: mov    rsi,rbx
    0x26f3415: lea    rdx,[rsp+0x100]
    0x26f341d: mov    r9,r14
    0x26f3420: push   QWORD PTR [rsp+0x28]
    0x26f3424: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26f3429: add    rsp,0x10
    0x26f342d: mov    r14,rax
    0x26f3430: mov    esi,0x1
    0x26f3435: mov    rdi,rbx
    0x26f3438: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f343d: mov    rdi,rbx
    0x26f3440: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f3445: test   r14,r14
    0x26f3448: je     26f3735
    0x26f344e: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3456: mov    DWORD PTR [rsp+0x78],eax
    0x26f345a: mov    rax,QWORD PTR [rdi]
    0x26f345d: call   QWORD PTR [rax+0xc0]
    0x26f3463: mov    r15,rax
    0x26f3466: mov    r13,r14
    0x26f3469: lea    r14,[rsp+0x40]
    0x26f346e: mov    rdi,r14
    0x26f3471: mov    rsi,r13
    0x26f3474: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3479: mov    rdi,r15
    0x26f347c: mov    rsi,r14
    0x26f347f: mov    edx,DWORD PTR [rsp+0x78]
    0x26f3483: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f3488: mov    r15,rax
    0x26f348b: mov    rdi,rbx
    0x26f348e: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f3493: xor    edx,edx
    0x26f3495: mov    rdi,rax
    0x26f3498: mov    rsi,r15
    0x26f349b: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f34a0: mov    r15d,eax
    0x26f34a3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f34a8: mov    QWORD PTR [rsp+0x78],rax
    0x26f34ad: mov    rax,QWORD PTR [rax]
    0x26f34b0: mov    rax,QWORD PTR [rax+0x68]
    0x26f34b4: mov    QWORD PTR [rsp+0x30],rax
    0x26f34b9: test   r15d,r15d
    0x26f34bc: mov    QWORD PTR [rsp+0x20],r13
    0x26f34c1: je     26f351f
    0x26f34c3: lea    rdi,[rsp+0x90]
    0x26f34cb: mov    rsi,r13
    0x26f34ce: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f34d3: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f34db: lea    rdi,[rsp+0x108]
    0x26f34e3: mov    rsi,r13
    0x26f34e6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f34eb: mov    edx,DWORD PTR [rsp+0x10c]
    0x26f34f2: xor    ecx,ecx
    0x26f34f4: mov    rdi,r14
    0x26f34f7: mov    esi,r15d
    0x26f34fa: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f34ff: xor    ecx,ecx
    0x26f3501: mov    rdi,QWORD PTR [rsp+0x78]
    0x26f3506: mov    rsi,rbx
    0x26f3509: mov    rdx,r14
    0x26f350c: call   QWORD PTR [rsp+0x30]
    0x26f3510: jmp    26f356c
    0x26f3512: mov    r13,QWORD PTR [rsp+0xd0]
    0x26f351a: jmp    26f3735
    0x26f351f: lea    rdi,[rsp+0x90]
    0x26f3527: mov    rsi,r13
    0x26f352a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f352f: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f3537: lea    rdi,[rsp+0x108]
    0x26f353f: mov    rsi,r13
    0x26f3542: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3547: mov    edx,DWORD PTR [rsp+0x10c]
    0x26f354e: xor    ecx,ecx
    0x26f3550: mov    rdi,r14
    0x26f3553: mov    esi,r15d
    0x26f3556: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f355b: xor    ecx,ecx
    0x26f355d: mov    rdi,QWORD PTR [rsp+0x78]
    0x26f3562: mov    rsi,rbx
    0x26f3565: mov    rdx,r14
    0x26f3568: call   QWORD PTR [rsp+0x30]
    0x26f356c: mov    rdi,r14
    0x26f356f: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f3574: lea    r15,[rsp+0x158]
    0x26f357c: mov    rdi,r15
    0x26f357f: mov    rsi,rbx
    0x26f3582: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f3587: xor    esi,esi
    0x26f3589: mov    rdi,r14
    0x26f358c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3591: mov    rdi,r15
    0x26f3594: mov    rsi,r14
    0x26f3597: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26f359c: test   al,al
    0x26f359e: mov    r13,QWORD PTR [rsp+0xd0]
    0x26f35a6: jne    26f35d4
    0x26f35a8: lea    r14,[rsp+0x178]
    0x26f35b0: mov    rdi,r14
    0x26f35b3: mov    rsi,QWORD PTR [rsp+0x20]
    0x26f35b8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f35bd: mov    rdi,rbx
    0x26f35c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f35c5: mov    rdi,r14
    0x26f35c8: mov    rsi,rax
    0x26f35cb: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f35d0: test   al,al
    0x26f35d2: je     26f35dc
    0x26f35d4: mov    rdi,rbx
    0x26f35d7: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f35dc: mov    r15,QWORD PTR [rsp+0x18]
    0x26f35e1: test   r15,r15
    0x26f35e4: je     26f36aa
    0x26f35ea: mov    rax,QWORD PTR [r15]
    0x26f35ed: mov    rax,QWORD PTR [rax+0x10]
    0x26f35f1: mov    QWORD PTR [rsp+0x78],rax
    0x26f35f6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f35fb: mov    rdi,rax
    0x26f35fe: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f3603: mov    DWORD PTR [rsp+0x30],eax
    0x26f3607: mov    rdi,r13
    0x26f360a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f360f: mov    DWORD PTR [rsp+0x8],eax
    0x26f3613: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3618: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f361d: mov    rdi,rax
    0x26f3620: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f3625: mov    QWORD PTR [rsp+0x10],rax
    0x26f362a: mov    rdi,rbx
    0x26f362d: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f3632: mov    rdi,rax
    0x26f3635: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f363a: mov    QWORD PTR [rsp+0x60],rax
    0x26f363f: lea    rdi,[rsp+0x40]
    0x26f3644: mov    r14,QWORD PTR [rsp+0x20]
    0x26f3649: mov    rsi,r14
    0x26f364c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3651: mov    eax,DWORD PTR [rsp+0x40]
    0x26f3655: mov    QWORD PTR [rsp+0x80],rax
    0x26f365d: lea    rdi,[rsp+0x90]
    0x26f3665: mov    rsi,r14
    0x26f3668: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f366d: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f3675: mov    eax,0x0
    0x26f367a: mov    rdi,r15
    0x26f367d: lea    rsi,[rip+0x812cfb]        # 2f0637f <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x29f>
    0x26f3684: mov    edx,DWORD PTR [rsp+0x30]
    0x26f3688: mov    ecx,DWORD PTR [rsp+0x8]
    0x26f368c: mov    r8,QWORD PTR [rsp+0x10]
    0x26f3691: mov    r9,QWORD PTR [rsp+0x60]
    0x26f3696: push   r10
    0x26f3698: push   QWORD PTR [rsp+0x88]
    0x26f369f: call   QWORD PTR [rsp+0x88]
    0x26f36a6: add    rsp,0x10
    0x26f36aa: xor    esi,esi
    0x26f36ac: mov    rdi,rbx
    0x26f36af: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f36b4: mov    r15d,eax
    0x26f36b7: mov    rdi,rbx
    0x26f36ba: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f36bf: cmp    r15d,eax
    0x26f36c2: jle    26f36d0
    0x26f36c4: xor    esi,esi
    0x26f36c6: mov    rdi,rbx
    0x26f36c9: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f36ce: jmp    26f36d8
    0x26f36d0: mov    rdi,rbx
    0x26f36d3: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f36d8: mov    r15d,DWORD PTR [rsp+0x2c]
    0x26f36dd: jmp    26f3735
    0x26f36df: nop
    0x26f36e0: mov    rdi,r13
    0x26f36e3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f36e8: mov    esi,DWORD PTR [rbp+0x0]
    0x26f36eb: mov    rdi,rax
    0x26f36ee: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f36f3: mov    rbx,rax
    0x26f36f6: test   rbx,rbx
    0x26f36f9: je     26f3735
    0x26f36fb: test   r15d,r15d
    0x26f36fe: js     26f3725
    0x26f3700: mov    rdi,rbx
    0x26f3703: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3708: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3710: mov    rsi,QWORD PTR [rsp+0x100]
    0x26f3718: mov    rdx,rax
    0x26f371b: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f3720: cmp    eax,r15d
    0x26f3723: jl     26f3735
    0x26f3725: mov    rdi,rbx
    0x26f3728: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f372d: test   eax,eax
    0x26f372f: jle    26f3293
    0x26f3735: add    rbp,0x4
    0x26f3739: cmp    r12,rbp
    0x26f373c: jne    26f36e0
    0x26f373e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3743: mov    rdi,rax
    0x26f3746: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f374b: xor    esi,esi
    0x26f374d: mov    rdi,rax
    0x26f3750: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x26f3755: mov    DWORD PTR [rsp+0x78],eax
    0x26f3759: lea    rdi,[rsp+0x108]
    0x26f3761: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f3766: mov    r14,QWORD PTR [rsp+0x38]
    0x26f376b: mov    rdi,r14
    0x26f376e: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26f3773: mov    r12,rax
    0x26f3776: mov    rdi,r14
    0x26f3779: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26f377e: mov    rbp,rax
    0x26f3781: cmp    r12,rbp
    0x26f3784: je     26f4651
    0x26f378a: mov    QWORD PTR [rsp+0x20],rbp
    0x26f378f: jmp    26f4590
    0x26f3794: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f3799: mov    rdi,QWORD PTR [rsp]
    0x26f379d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f37a2: mov    DWORD PTR [rsp+0x30],eax
    0x26f37a6: mov    rdi,QWORD PTR [rsp]
    0x26f37aa: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26f37af: mov    r15d,eax
    0x26f37b2: mov    rdi,QWORD PTR [rsp]
    0x26f37b6: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26f37bb: mov    ebx,eax
    0x26f37bd: mov    rdi,QWORD PTR [rsp]
    0x26f37c1: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f37c6: cmp    eax,0x2
    0x26f37c9: jne    26f37fe
    0x26f37cb: mov    rdi,QWORD PTR [rsp]
    0x26f37cf: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f37d4: mov    rdi,rax
    0x26f37d7: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26f37dc: test   al,al
    0x26f37de: je     26f37fe
    0x26f37e0: mov    rdi,QWORD PTR [rsp]
    0x26f37e4: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f37e9: mov    esi,0x3
    0x26f37ee: mov    rdi,rax
    0x26f37f1: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26f37f6: test   al,al
    0x26f37f8: je     26f3d00
    0x26f37fe: xor    eax,eax
    0x26f3800: cvtsi2ss xmm0,r15d
    0x26f3805: cvtsi2ss xmm1,ebx
    0x26f3809: mulss  xmm1,DWORD PTR [rsp+0xcc]
    0x26f3812: ucomiss xmm0,xmm1
    0x26f3815: jae    26f381f
    0x26f3817: test   al,al
    0x26f3819: je     26f4644
    0x26f381f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3824: mov    rdi,rax
    0x26f3827: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x26f382c: mov    rdi,rax
    0x26f382f: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x26f3834: mov    QWORD PTR [rsp+0x10],rax
    0x26f3839: call   1ef89c0 <GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql()@plt>
    0x26f383e: mov    rbx,rax
    0x26f3841: mov    rdi,QWORD PTR [rsp]
    0x26f3845: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26f384a: mov    rdi,rax
    0x26f384d: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x26f3852: test   al,al
    0x26f3854: je     26f3b57
    0x26f385a: mov    rdi,QWORD PTR [rsp]
    0x26f385e: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26f3863: mov    QWORD PTR [rsp+0x60],rax
    0x26f3868: xor    esi,esi
    0x26f386a: lea    rdi,[rsp+0x70]
    0x26f386f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3874: mov    rdi,r13
    0x26f3877: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26f387c: lea    rdi,[rsp+0xe8]
    0x26f3884: mov    rsi,rax
    0x26f3887: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x26f388c: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f3894: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x26f3899: mov    rbx,rax
    0x26f389c: mov    rdi,rbx
    0x26f389f: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x26f38a4: mov    r15,rax
    0x26f38a7: mov    rdi,rbx
    0x26f38aa: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x26f38af: mov    rcx,r15
    0x26f38b2: mov    r15,rax
    0x26f38b5: cmp    rcx,r15
    0x26f38b8: je     26f3b57
    0x26f38be: mov    DWORD PTR [rsp+0x8c],0xffffffff
    0x26f38c9: lea    rbx,[rsp+0x40]
    0x26f38ce: mov    QWORD PTR [rsp+0x120],r15
    0x26f38d6: mov    QWORD PTR [rsp+0x8],rcx
    0x26f38db: mov    rdi,QWORD PTR [rcx]
    0x26f38de: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x26f38e3: xor    edx,edx
    0x26f38e5: mov    rdi,QWORD PTR [rsp+0x60]
    0x26f38ea: mov    DWORD PTR [rsp+0x80],eax
    0x26f38f1: mov    esi,eax
    0x26f38f3: call   1e0ec10 <GameCore::Unit::Experience::CanEarnPromotion(GameCore::UnitPromotionTypes, bool) const@plt>
    0x26f38f8: test   al,al
    0x26f38fa: je     26f3a3c
    0x26f3900: mov    rax,QWORD PTR [rsp+0x8]
    0x26f3905: mov    rdi,QWORD PTR [rax]
    0x26f3908: call   1fa20c0 <GameCore::Definition::UnitPromotion::GetUnitPromotionType() const@plt>
    0x26f390d: mov    rsi,QWORD PTR [rsp+0x10]
    0x26f3912: mov    rdi,rbx
    0x26f3915: mov    rdx,QWORD PTR [rsp+0xb0]
    0x26f391d: mov    rcx,rax
    0x26f3920: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x26f3925: lea    rbx,[rsp+0x90]
    0x26f392d: mov    rdi,rbx
    0x26f3930: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f3935: mov    rax,QWORD PTR [rsp+0x48]
    0x26f393a: sub    rax,QWORD PTR [rsp+0x40]
    0x26f393f: shr    rax,0x4
    0x26f3943: mov    esi,eax
    0x26f3945: mov    rdi,rbx
    0x26f3948: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f394d: mov    r15,QWORD PTR [rsp+0x40]
    0x26f3952: mov    r14,QWORD PTR [rsp+0x48]
    0x26f3957: cmp    r15,r14
    0x26f395a: je     26f399b
    0x26f395c: mov    rdi,rbx
    0x26f395f: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26f3964: mov    rbx,rax
    0x26f3967: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f396c: mov    rdi,rax
    0x26f396f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f3974: mov    rdi,rax
    0x26f3977: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x26f397c: mov    rdi,rax
    0x26f397f: mov    rsi,r15
    0x26f3982: mov    rdx,rbx
    0x26f3985: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x26f398a: add    r15,0x10
    0x26f398e: cmp    r14,r15
    0x26f3991: lea    rbx,[rsp+0x90]
    0x26f3999: jne    26f395c
    0x26f399b: lea    r15,[rsp+0x148]
    0x26f39a3: mov    rdi,r15
    0x26f39a6: lea    rsi,[rsp+0xe8]
    0x26f39ae: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26f39b3: lea    r14,[rsp+0x150]
    0x26f39bb: mov    ebp,DWORD PTR [rsp+0x80]
    0x26f39c2: mov    r9,QWORD PTR [rsp]
    0x26f39c6: sub    rsp,0x8
    0x26f39ca: mov    ecx,0x0
    0x26f39cf: mov    rdi,r14
    0x26f39d2: mov    esi,ebp
    0x26f39d4: mov    rdx,r15
    0x26f39d7: mov    r8d,DWORD PTR [rsp+0x80]
    0x26f39df: push   rbx
    0x26f39e0: call   1e176d0 <GameCore::AI::ValueManager::Value(GameCore::UnitPromotionTypes, FixedPointT<8u>, int, int, GameCore::Unit::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26f39e5: add    rsp,0x10
    0x26f39e9: mov    rdi,r14
    0x26f39ec: lea    rsi,[rsp+0x70]
    0x26f39f1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f39f6: test   al,al
    0x26f39f8: je     26f3a0e
    0x26f39fa: lea    rdi,[rsp+0x70]
    0x26f39ff: mov    rsi,r14
    0x26f3a02: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26f3a07: mov    DWORD PTR [rsp+0x8c],ebp
    0x26f3a0e: mov    rdi,rbx
    0x26f3a11: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f3a16: lea    rbx,[rsp+0x40]
    0x26f3a1b: mov    rdi,rbx
    0x26f3a1e: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x26f3a23: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3a28: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f3a2d: mov    rcx,QWORD PTR [rsp+0x8]
    0x26f3a32: mov    r15,QWORD PTR [rsp+0x120]
    0x26f3a3a: jmp    26f3a41
    0x26f3a3c: mov    rcx,QWORD PTR [rsp+0x8]
    0x26f3a41: add    rcx,0x8
    0x26f3a45: cmp    rcx,r15
    0x26f3a48: jne    26f38d6
    0x26f3a4e: cmp    DWORD PTR [rsp+0x8c],0xffffffff
    0x26f3a56: je     26f3b57
    0x26f3a5c: lea    rbx,[rsp+0x40]
    0x26f3a61: mov    rdi,rbx
    0x26f3a64: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26f3a69: mov    edi,DWORD PTR [rsp+0x8c]
    0x26f3a70: mov    rsi,rbx
    0x26f3a73: call   1f98f40 <GameCore::Unit::Commands::Promote::MakeRequests(GameCore::UnitPromotionTypes, GameCore::Unit::Commands::Request*)@plt>
    0x26f3a78: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3a7d: mov    rcx,QWORD PTR [rax]
    0x26f3a80: mov    rsi,QWORD PTR [rsp]
    0x26f3a84: mov    rdi,rax
    0x26f3a87: call   QWORD PTR [rcx+0x70]
    0x26f3a8a: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26f3a8f: mov    rbx,QWORD PTR [rax]
    0x26f3a92: mov    rsi,QWORD PTR [rsp]
    0x26f3a96: xor    ecx,ecx
    0x26f3a98: xor    r8d,r8d
    0x26f3a9b: mov    rdi,rax
    0x26f3a9e: lea    rdx,[rsp+0x40]
    0x26f3aa3: call   QWORD PTR [rbx+0x50]
    0x26f3aa6: test   al,al
    0x26f3aa8: je     26f3ac1
    0x26f3aaa: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26f3aaf: mov    rcx,QWORD PTR [rax]
    0x26f3ab2: mov    rsi,QWORD PTR [rsp]
    0x26f3ab6: mov    rdi,rax
    0x26f3ab9: lea    rdx,[rsp+0x40]
    0x26f3abe: call   QWORD PTR [rcx+0x60]
    0x26f3ac1: mov    rdi,QWORD PTR [rsp]
    0x26f3ac5: mov    esi,0x1
    0x26f3aca: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f3acf: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f3ad5: je     26f3b48
    0x26f3ad7: mov    rax,QWORD PTR [rsp+0x18]
    0x26f3adc: mov    rax,QWORD PTR [rax]
    0x26f3adf: mov    r14,QWORD PTR [rax+0x10]
    0x26f3ae3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3ae8: mov    rdi,rax
    0x26f3aeb: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f3af0: mov    DWORD PTR [rsp+0x8],eax
    0x26f3af4: mov    rdi,r13
    0x26f3af7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f3afc: mov    DWORD PTR [rsp+0x10],eax
    0x26f3b00: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3b05: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f3b0a: mov    rdi,rax
    0x26f3b0d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f3b12: mov    r15,rax
    0x26f3b15: mov    rdi,QWORD PTR [rsp]
    0x26f3b19: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f3b1e: mov    rdi,rax
    0x26f3b21: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f3b26: mov    rbx,rax
    0x26f3b29: xor    eax,eax
    0x26f3b2b: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f3b30: lea    rsi,[rip+0x81287c]        # 2f063b3 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x2d3>
    0x26f3b37: mov    edx,DWORD PTR [rsp+0x8]
    0x26f3b3b: mov    ecx,DWORD PTR [rsp+0x10]
    0x26f3b3f: mov    r8,r15
    0x26f3b42: mov    r9,rbx
    0x26f3b45: call   r14
    0x26f3b48: lea    rdi,[rsp+0x40]
    0x26f3b4d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26f3b52: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3b57: mov    rdi,QWORD PTR [rsp]
    0x26f3b5b: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f3b60: test   eax,eax
    0x26f3b62: jg     26f4644
    0x26f3b68: mov    rdi,QWORD PTR [rsp]
    0x26f3b6c: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f3b71: test   eax,eax
    0x26f3b73: je     26f3d2a
    0x26f3b79: mov    rdi,QWORD PTR [rsp]
    0x26f3b7d: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f3b82: cmp    eax,0x2
    0x26f3b85: jne    26f3f42
    0x26f3b8b: mov    rdi,QWORD PTR [rsp]
    0x26f3b8f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3b94: mov    rdi,rax
    0x26f3b97: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26f3b9c: test   al,al
    0x26f3b9e: je     26f3f42
    0x26f3ba4: mov    rbx,QWORD PTR [rsp]
    0x26f3ba8: mov    rdi,rbx
    0x26f3bab: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f3bb0: lea    r15,[rsp+0x140]
    0x26f3bb8: mov    rdi,r15
    0x26f3bbb: mov    rsi,rax
    0x26f3bbe: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f3bc3: lea    rbp,[rsp+0x170]
    0x26f3bcb: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3bd0: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f3bd5: mov    rdi,rbp
    0x26f3bd8: mov    rsi,rax
    0x26f3bdb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f3be0: sub    rsp,0x8
    0x26f3be4: mov    ecx,0x0
    0x26f3be9: xor    r8d,r8d
    0x26f3bec: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3bf4: mov    rsi,rbx
    0x26f3bf7: mov    rdx,r15
    0x26f3bfa: mov    r9,rbp
    0x26f3bfd: push   0x0
    0x26f3bff: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26f3c04: add    rsp,0x10
    0x26f3c08: mov    rbx,rax
    0x26f3c0b: mov    rdi,QWORD PTR [rsp]
    0x26f3c0f: mov    esi,0x1
    0x26f3c14: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f3c19: mov    rdi,QWORD PTR [rsp]
    0x26f3c1d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f3c22: mov    r15d,eax
    0x26f3c25: test   rbx,rbx
    0x26f3c28: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f3c2d: je     26f3f42
    0x26f3c33: mov    QWORD PTR [rsp+0x8],rbx
    0x26f3c38: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3c40: mov    rax,QWORD PTR [rdi]
    0x26f3c43: call   QWORD PTR [rax+0xc0]
    0x26f3c49: mov    rbx,rax
    0x26f3c4c: lea    r14,[rsp+0x40]
    0x26f3c51: mov    rdi,r14
    0x26f3c54: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f3c59: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3c5e: mov    rdi,rbx
    0x26f3c61: mov    rsi,r14
    0x26f3c64: mov    edx,r15d
    0x26f3c67: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f3c6c: mov    rbx,rax
    0x26f3c6f: mov    rdi,QWORD PTR [rsp]
    0x26f3c73: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f3c78: xor    edx,edx
    0x26f3c7a: mov    rdi,rax
    0x26f3c7d: mov    rsi,rbx
    0x26f3c80: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f3c85: test   eax,eax
    0x26f3c87: je     26f3d82
    0x26f3c8d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3c92: mov    rbx,rax
    0x26f3c95: mov    rax,QWORD PTR [rbx]
    0x26f3c98: mov    rax,QWORD PTR [rax+0x68]
    0x26f3c9c: mov    QWORD PTR [rsp+0x10],rax
    0x26f3ca1: mov    rax,QWORD PTR [rsp]
    0x26f3ca5: mov    QWORD PTR [rsp+0x60],rax
    0x26f3caa: lea    rdi,[rsp+0x90]
    0x26f3cb2: mov    r14,QWORD PTR [rsp+0x8]
    0x26f3cb7: mov    rsi,r14
    0x26f3cba: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3cbf: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f3cc7: lea    rdi,[rsp+0x70]
    0x26f3ccc: mov    rsi,r14
    0x26f3ccf: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3cd4: lea    r14,[rsp+0x40]
    0x26f3cd9: mov    edx,DWORD PTR [rsp+0x74]
    0x26f3cdd: xor    ecx,ecx
    0x26f3cdf: mov    rdi,r14
    0x26f3ce2: mov    esi,r15d
    0x26f3ce5: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f3cea: xor    ecx,ecx
    0x26f3cec: mov    rdi,rbx
    0x26f3cef: mov    rsi,QWORD PTR [rsp+0x60]
    0x26f3cf4: mov    rdx,r14
    0x26f3cf7: call   QWORD PTR [rsp+0x10]
    0x26f3cfb: jmp    26f3df0
    0x26f3d00: mov    rdi,QWORD PTR [rsp]
    0x26f3d04: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3d09: mov    rdi,rax
    0x26f3d0c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26f3d11: mov    rdi,QWORD PTR [rsp+0xb8]
    0x26f3d19: mov    esi,eax
    0x26f3d1b: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26f3d20: test   eax,eax
    0x26f3d22: setg   al
    0x26f3d25: jmp    26f3800
    0x26f3d2a: mov    rdi,QWORD PTR [rsp]
    0x26f3d2e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3d33: test   rax,rax
    0x26f3d36: je     26f3b79
    0x26f3d3c: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x26f3d41: mov    r15,rax
    0x26f3d44: mov    rdi,r13
    0x26f3d47: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f3d4c: mov    ebx,eax
    0x26f3d4e: mov    rdi,QWORD PTR [rsp]
    0x26f3d52: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3d57: mov    rdi,r15
    0x26f3d5a: mov    esi,ebx
    0x26f3d5c: mov    rdx,rax
    0x26f3d5f: call   1e6bfe0 <GameCore::Rules::Movement::Instance::GetDiplomaticTerritory(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*)@plt>
    0x26f3d64: cmp    eax,0x1
    0x26f3d67: je     26f3b79
    0x26f3d6d: lea    rdi,[rsp+0x108]
    0x26f3d75: mov    rsi,rsp
    0x26f3d78: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26f3d7d: jmp    26f4644
    0x26f3d82: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3d87: mov    rbx,rax
    0x26f3d8a: mov    rax,QWORD PTR [rbx]
    0x26f3d8d: mov    rax,QWORD PTR [rax+0x68]
    0x26f3d91: mov    QWORD PTR [rsp+0x10],rax
    0x26f3d96: mov    rax,QWORD PTR [rsp]
    0x26f3d9a: mov    QWORD PTR [rsp+0x60],rax
    0x26f3d9f: lea    rdi,[rsp+0x90]
    0x26f3da7: mov    r14,QWORD PTR [rsp+0x8]
    0x26f3dac: mov    rsi,r14
    0x26f3daf: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3db4: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f3dbc: lea    rdi,[rsp+0x70]
    0x26f3dc1: mov    rsi,r14
    0x26f3dc4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3dc9: lea    r14,[rsp+0x40]
    0x26f3dce: mov    edx,DWORD PTR [rsp+0x74]
    0x26f3dd2: xor    ecx,ecx
    0x26f3dd4: mov    rdi,r14
    0x26f3dd7: mov    esi,r15d
    0x26f3dda: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f3ddf: xor    ecx,ecx
    0x26f3de1: mov    rdi,rbx
    0x26f3de4: mov    rsi,QWORD PTR [rsp+0x60]
    0x26f3de9: mov    rdx,r14
    0x26f3dec: call   QWORD PTR [rsp+0x10]
    0x26f3df0: mov    rdi,r14
    0x26f3df3: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f3df8: mov    rsi,QWORD PTR [rsp]
    0x26f3dfc: lea    rdi,[rsp+0xe0]
    0x26f3e04: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f3e09: xor    esi,esi
    0x26f3e0b: lea    rbx,[rsp+0x40]
    0x26f3e10: mov    rdi,rbx
    0x26f3e13: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3e18: lea    rdi,[rsp+0xe0]
    0x26f3e20: mov    rsi,rbx
    0x26f3e23: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26f3e28: test   al,al
    0x26f3e2a: jne    26f3e5b
    0x26f3e2c: lea    rdi,[rsp+0x138]
    0x26f3e34: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f3e39: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3e3e: mov    rdi,QWORD PTR [rsp]
    0x26f3e42: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3e47: lea    rdi,[rsp+0x138]
    0x26f3e4f: mov    rsi,rax
    0x26f3e52: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f3e57: test   al,al
    0x26f3e59: je     26f3e64
    0x26f3e5b: mov    rdi,QWORD PTR [rsp]
    0x26f3e5f: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f3e64: mov    rax,QWORD PTR [rsp+0x18]
    0x26f3e69: test   rax,rax
    0x26f3e6c: je     26f3f2c
    0x26f3e72: mov    rax,QWORD PTR [rax]
    0x26f3e75: mov    rbx,QWORD PTR [rax+0x10]
    0x26f3e79: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3e7e: mov    rdi,rax
    0x26f3e81: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f3e86: mov    DWORD PTR [rsp+0x10],eax
    0x26f3e8a: mov    rdi,r13
    0x26f3e8d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f3e92: mov    DWORD PTR [rsp+0x60],eax
    0x26f3e96: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3e9b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f3ea0: mov    rdi,rax
    0x26f3ea3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f3ea8: mov    QWORD PTR [rsp+0x80],rax
    0x26f3eb0: mov    rdi,QWORD PTR [rsp]
    0x26f3eb4: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f3eb9: mov    rdi,rax
    0x26f3ebc: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f3ec1: mov    r15,rax
    0x26f3ec4: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f3ecc: lea    rdi,[rsp+0x40]
    0x26f3ed1: mov    r14,QWORD PTR [rsp+0x8]
    0x26f3ed6: mov    rsi,r14
    0x26f3ed9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3ede: mov    ebx,DWORD PTR [rsp+0x40]
    0x26f3ee2: lea    rdi,[rsp+0x90]
    0x26f3eea: mov    rsi,r14
    0x26f3eed: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3ef2: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f3efa: mov    eax,0x0
    0x26f3eff: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f3f04: lea    rsi,[rip+0x812474]        # 2f0637f <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x29f>
    0x26f3f0b: mov    edx,DWORD PTR [rsp+0x10]
    0x26f3f0f: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f3f13: mov    r8,QWORD PTR [rsp+0x80]
    0x26f3f1b: mov    r9,r15
    0x26f3f1e: push   r10
    0x26f3f20: push   rbx
    0x26f3f21: call   QWORD PTR [rsp+0xc0]
    0x26f3f28: add    rsp,0x10
    0x26f3f2c: mov    rdi,QWORD PTR [rsp]
    0x26f3f30: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f3f35: test   al,al
    0x26f3f37: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3f3c: jne    26f4644
    0x26f3f42: mov    rdi,QWORD PTR [rsp]
    0x26f3f46: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f3f4b: test   al,al
    0x26f3f4d: je     26f4131
    0x26f3f53: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3f58: mov    rbx,rax
    0x26f3f5b: mov    rax,QWORD PTR [rbx]
    0x26f3f5e: mov    r14,QWORD PTR [rax+0x50]
    0x26f3f62: mov    r15,QWORD PTR [rsp]
    0x26f3f66: lea    rax,[rsp+0x40]
    0x26f3f6b: mov    rdi,rax
    0x26f3f6e: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f3f73: xor    ecx,ecx
    0x26f3f75: xor    r8d,r8d
    0x26f3f78: xor    r9d,r9d
    0x26f3f7b: mov    rdi,rbx
    0x26f3f7e: mov    rsi,r15
    0x26f3f81: lea    r15,[rsp+0x40]
    0x26f3f86: mov    rdx,r15
    0x26f3f89: call   r14
    0x26f3f8c: mov    ebx,eax
    0x26f3f8e: mov    rdi,r15
    0x26f3f91: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f3f96: test   bl,bl
    0x26f3f98: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3f9d: je     26f4131
    0x26f3fa3: mov    rdi,QWORD PTR [rsp]
    0x26f3fa7: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3fac: mov    rbx,rax
    0x26f3faf: mov    rax,QWORD PTR [rbx]
    0x26f3fb2: mov    rdi,rbx
    0x26f3fb5: call   QWORD PTR [rax+0x38]
    0x26f3fb8: mov    rdi,rax
    0x26f3fbb: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26f3fc0: mov    r14d,eax
    0x26f3fc3: mov    QWORD PTR [rsp+0x8],rbx
    0x26f3fc8: mov    rdi,rbx
    0x26f3fcb: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26f3fd0: mov    r15d,eax
    0x26f3fd3: cmp    r14d,0xffffffff
    0x26f3fd7: je     26f3fef
    0x26f3fd9: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f3fde: mov    rsi,QWORD PTR [rsp]
    0x26f3fe2: mov    rdi,rax
    0x26f3fe5: mov    edx,r14d
    0x26f3fe8: call   1f85bd0 <GameCore::Rules::Combat::Instance::CalculatePlunder(GameCore::Unit::Instance const*, GameCore::DistrictTypes)@plt>
    0x26f3fed: jmp    26f400d
    0x26f3fef: cmp    r15d,0xffffffff
    0x26f3ff3: je     26f411b
    0x26f3ff9: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f3ffe: mov    rsi,QWORD PTR [rsp]
    0x26f4002: mov    rdi,rax
    0x26f4005: mov    edx,r15d
    0x26f4008: call   1ebaa60 <GameCore::Rules::Combat::Instance::CalculatePlunder(GameCore::Unit::Instance const*, GameCore::ImprovementTypes)@plt>
    0x26f400d: test   eax,eax
    0x26f400f: jle    26f411b
    0x26f4015: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f401a: mov    rbx,rax
    0x26f401d: mov    rax,QWORD PTR [rbx]
    0x26f4020: mov    r14,QWORD PTR [rax+0x68]
    0x26f4024: mov    r15,QWORD PTR [rsp]
    0x26f4028: lea    rax,[rsp+0x40]
    0x26f402d: mov    rdi,rax
    0x26f4030: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f4035: xor    ecx,ecx
    0x26f4037: mov    rdi,rbx
    0x26f403a: mov    rsi,r15
    0x26f403d: lea    rbx,[rsp+0x40]
    0x26f4042: mov    rdx,rbx
    0x26f4045: call   r14
    0x26f4048: mov    rdi,rbx
    0x26f404b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4050: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f4056: je     26f411b
    0x26f405c: mov    rax,QWORD PTR [rsp+0x18]
    0x26f4061: mov    rax,QWORD PTR [rax]
    0x26f4064: mov    rbx,QWORD PTR [rax+0x10]
    0x26f4068: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f406d: mov    rdi,rax
    0x26f4070: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f4075: mov    DWORD PTR [rsp+0x10],eax
    0x26f4079: mov    rdi,r13
    0x26f407c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f4081: mov    DWORD PTR [rsp+0x60],eax
    0x26f4085: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f408a: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f408f: mov    rdi,rax
    0x26f4092: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f4097: mov    QWORD PTR [rsp+0x80],rax
    0x26f409f: mov    rdi,QWORD PTR [rsp]
    0x26f40a3: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f40a8: mov    rdi,rax
    0x26f40ab: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f40b0: mov    r15,rax
    0x26f40b3: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f40bb: lea    rdi,[rsp+0x40]
    0x26f40c0: mov    r14,QWORD PTR [rsp+0x8]
    0x26f40c5: mov    rsi,r14
    0x26f40c8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f40cd: mov    ebx,DWORD PTR [rsp+0x40]
    0x26f40d1: lea    rdi,[rsp+0x90]
    0x26f40d9: mov    rsi,r14
    0x26f40dc: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f40e1: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f40e9: mov    eax,0x0
    0x26f40ee: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f40f3: lea    rsi,[rip+0x8122ea]        # 2f063e4 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x304>
    0x26f40fa: mov    edx,DWORD PTR [rsp+0x10]
    0x26f40fe: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f4102: mov    r8,QWORD PTR [rsp+0x80]
    0x26f410a: mov    r9,r15
    0x26f410d: push   r10
    0x26f410f: push   rbx
    0x26f4110: call   QWORD PTR [rsp+0xc0]
    0x26f4117: add    rsp,0x10
    0x26f411b: mov    rdi,QWORD PTR [rsp]
    0x26f411f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f4124: test   al,al
    0x26f4126: mov    r14,QWORD PTR [rsp+0x38]
    0x26f412b: jne    26f4644
    0x26f4131: mov    rdi,QWORD PTR [rsp]
    0x26f4135: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f413a: test   al,al
    0x26f413c: je     26f4644
    0x26f4142: mov    rdi,r13
    0x26f4145: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x26f414a: test   al,al
    0x26f414c: jne    26f4644
    0x26f4152: mov    rdi,QWORD PTR [rsp]
    0x26f4156: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f415b: mov    rdi,rax
    0x26f415e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26f4163: cmp    eax,0xffffffff
    0x26f4166: je     26f4187
    0x26f4168: mov    rdi,QWORD PTR [rsp]
    0x26f416c: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f4171: mov    rdi,rax
    0x26f4174: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26f4179: mov    rdi,r13
    0x26f417c: mov    esi,eax
    0x26f417e: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26f4183: test   al,al
    0x26f4185: jne    26f41a8
    0x26f4187: mov    rdi,QWORD PTR [rsp]
    0x26f418b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f4190: mov    rdi,QWORD PTR [rsp+0xb8]
    0x26f4198: mov    rsi,rax
    0x26f419b: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26f41a0: test   eax,eax
    0x26f41a2: jle    26f446a
    0x26f41a8: mov    rbx,QWORD PTR [rsp]
    0x26f41ac: mov    rdi,rbx
    0x26f41af: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f41b4: lea    rdi,[rsp+0xd8]
    0x26f41bc: mov    rsi,rax
    0x26f41bf: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f41c4: lea    rbp,[rsp+0x168]
    0x26f41cc: mov    rdi,rbp
    0x26f41cf: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f41d4: sub    rsp,0x8
    0x26f41d8: mov    ecx,0x0
    0x26f41dd: xor    r8d,r8d
    0x26f41e0: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f41e8: mov    rsi,rbx
    0x26f41eb: lea    rdx,[rsp+0xe0]
    0x26f41f3: mov    r9,rbp
    0x26f41f6: mov    rbp,QWORD PTR [rsp+0x28]
    0x26f41fb: push   0x0
    0x26f41fd: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26f4202: add    rsp,0x10
    0x26f4206: mov    r15,rax
    0x26f4209: mov    rdi,QWORD PTR [rsp]
    0x26f420d: mov    esi,0x1
    0x26f4212: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f4217: test   r15,r15
    0x26f421a: je     26f446a
    0x26f4220: lea    rdi,[rsp+0x130]
    0x26f4228: mov    rsi,r15
    0x26f422b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4230: mov    rdi,QWORD PTR [rsp]
    0x26f4234: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f4239: lea    rdi,[rsp+0x130]
    0x26f4241: mov    rsi,rax
    0x26f4244: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f4249: test   al,al
    0x26f424b: je     26f446a
    0x26f4251: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f4259: mov    rax,QWORD PTR [rdi]
    0x26f425c: call   QWORD PTR [rax+0xc0]
    0x26f4262: mov    rbx,rax
    0x26f4265: lea    r14,[rsp+0x40]
    0x26f426a: mov    rdi,r14
    0x26f426d: mov    rsi,r15
    0x26f4270: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4275: mov    rdi,rbx
    0x26f4278: mov    rsi,r14
    0x26f427b: mov    edx,DWORD PTR [rsp+0x30]
    0x26f427f: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f4284: mov    rbx,rax
    0x26f4287: mov    rdi,QWORD PTR [rsp]
    0x26f428b: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f4290: xor    edx,edx
    0x26f4292: mov    rdi,rax
    0x26f4295: mov    rsi,rbx
    0x26f4298: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f429d: test   eax,eax
    0x26f429f: je     26f4318
    0x26f42a1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f42a6: mov    QWORD PTR [rsp+0x30],rax
    0x26f42ab: mov    rax,QWORD PTR [rax]
    0x26f42ae: mov    r14,QWORD PTR [rax+0x68]
    0x26f42b2: mov    rax,QWORD PTR [rsp]
    0x26f42b6: mov    QWORD PTR [rsp+0x8],rax
    0x26f42bb: lea    rdi,[rsp+0x90]
    0x26f42c3: mov    rsi,r15
    0x26f42c6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f42cb: mov    ebx,DWORD PTR [rsp+0x90]
    0x26f42d2: lea    rdi,[rsp+0x70]
    0x26f42d7: mov    rsi,r15
    0x26f42da: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f42df: lea    rax,[rsp+0x40]
    0x26f42e4: mov    rdi,rax
    0x26f42e7: mov    edx,DWORD PTR [rsp+0x74]
    0x26f42eb: xor    ecx,ecx
    0x26f42ed: mov    esi,ebx
    0x26f42ef: mov    rbx,rdi
    0x26f42f2: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f42f7: mov    rdx,rbx
    0x26f42fa: xor    ecx,ecx
    0x26f42fc: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f4301: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f4306: call   r14
    0x26f4309: mov    rdi,rbx
    0x26f430c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4311: mov    r14,QWORD PTR [rsp+0x38]
    0x26f4316: jmp    26f438e
    0x26f4318: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f431d: mov    rbp,rax
    0x26f4320: mov    rax,QWORD PTR [rbp+0x0]
    0x26f4324: mov    r14,QWORD PTR [rax+0x68]
    0x26f4328: mov    rax,QWORD PTR [rsp]
    0x26f432c: mov    QWORD PTR [rsp+0x30],rax
    0x26f4331: lea    rdi,[rsp+0x90]
    0x26f4339: mov    rsi,r15
    0x26f433c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4341: mov    ebx,DWORD PTR [rsp+0x90]
    0x26f4348: lea    rdi,[rsp+0x70]
    0x26f434d: mov    rsi,r15
    0x26f4350: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4355: mov    edx,DWORD PTR [rsp+0x74]
    0x26f4359: xor    ecx,ecx
    0x26f435b: lea    rdi,[rsp+0x40]
    0x26f4360: mov    esi,ebx
    0x26f4362: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f4367: xor    ecx,ecx
    0x26f4369: mov    rdi,rbp
    0x26f436c: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f4371: lea    rbx,[rsp+0x40]
    0x26f4376: mov    rdx,rbx
    0x26f4379: call   r14
    0x26f437c: mov    rdi,rbx
    0x26f437f: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4384: mov    r14,QWORD PTR [rsp+0x38]
    0x26f4389: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f438e: mov    rdi,QWORD PTR [rsp]
    0x26f4392: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f4397: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f439d: je     26f4459
    0x26f43a3: mov    rax,QWORD PTR [rsp+0x18]
    0x26f43a8: mov    rax,QWORD PTR [rax]
    0x26f43ab: mov    r14,QWORD PTR [rax+0x10]
    0x26f43af: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f43b4: mov    rdi,rax
    0x26f43b7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f43bc: mov    ebp,eax
    0x26f43be: mov    rdi,r13
    0x26f43c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f43c6: mov    DWORD PTR [rsp+0x30],eax
    0x26f43ca: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f43cf: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f43d4: mov    rdi,rax
    0x26f43d7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f43dc: mov    QWORD PTR [rsp+0x8],rax
    0x26f43e1: mov    rdi,QWORD PTR [rsp]
    0x26f43e5: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f43ea: mov    rdi,rax
    0x26f43ed: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f43f2: mov    rbx,rax
    0x26f43f5: mov    QWORD PTR [rsp+0x10],r14
    0x26f43fa: lea    rdi,[rsp+0x40]
    0x26f43ff: mov    rsi,r15
    0x26f4402: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4407: mov    r14d,DWORD PTR [rsp+0x40]
    0x26f440c: lea    rdi,[rsp+0x90]
    0x26f4414: mov    rsi,r15
    0x26f4417: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f441c: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f4424: mov    eax,0x0
    0x26f4429: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f442e: lea    rsi,[rip+0x811f4a]        # 2f0637f <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x29f>
    0x26f4435: mov    edx,ebp
    0x26f4437: mov    ecx,DWORD PTR [rsp+0x30]
    0x26f443b: mov    r8,QWORD PTR [rsp+0x8]
    0x26f4440: mov    r9,rbx
    0x26f4443: push   r10
    0x26f4445: push   r14
    0x26f4447: call   QWORD PTR [rsp+0x20]
    0x26f444b: add    rsp,0x10
    0x26f444f: mov    r14,QWORD PTR [rsp+0x38]
    0x26f4454: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f4459: mov    rdi,QWORD PTR [rsp]
    0x26f445d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f4462: test   al,al
    0x26f4464: jne    26f4644
    0x26f446a: lea    rdi,[rsp+0x40]
    0x26f446f: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f4474: mov    rdi,QWORD PTR [rsp]
    0x26f4478: call   1e4a660 <GameCore::Unit::Instance::IsFortifyable() const@plt>
    0x26f447d: test   al,al
    0x26f447f: je     26f44a0
    0x26f4481: lea    rbx,[rsp+0x90]
    0x26f4489: mov    rdi,rbx
    0x26f448c: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x26f4491: lea    rdi,[rsp+0x40]
    0x26f4496: mov    rsi,rbx
    0x26f4499: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26f449e: jmp    26f44bd
    0x26f44a0: lea    rbx,[rsp+0x90]
    0x26f44a8: mov    rdi,rbx
    0x26f44ab: call   1e0b5b0 <GameCore::Unit::Operations::SkipTurn::MakeRequest()@plt>
    0x26f44b0: lea    rdi,[rsp+0x40]
    0x26f44b5: mov    rsi,rbx
    0x26f44b8: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26f44bd: mov    rdi,rbx
    0x26f44c0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f44c5: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f44ca: mov    rbx,QWORD PTR [rax]
    0x26f44cd: mov    rsi,QWORD PTR [rsp]
    0x26f44d1: xor    ecx,ecx
    0x26f44d3: mov    rdi,rax
    0x26f44d6: lea    rdx,[rsp+0x40]
    0x26f44db: call   QWORD PTR [rbx+0x68]
    0x26f44de: mov    rdi,QWORD PTR [rsp]
    0x26f44e2: mov    esi,0x1
    0x26f44e7: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f44ec: mov    rdi,QWORD PTR [rsp]
    0x26f44f0: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f44f5: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f44fb: je     26f456e
    0x26f44fd: mov    rax,QWORD PTR [rsp+0x18]
    0x26f4502: mov    rax,QWORD PTR [rax]
    0x26f4505: mov    r14,QWORD PTR [rax+0x10]
    0x26f4509: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f450e: mov    rdi,rax
    0x26f4511: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f4516: mov    DWORD PTR [rsp+0x30],eax
    0x26f451a: mov    rdi,r13
    0x26f451d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f4522: mov    DWORD PTR [rsp+0x8],eax
    0x26f4526: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f452b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f4530: mov    rdi,rax
    0x26f4533: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f4538: mov    r15,rax
    0x26f453b: mov    rdi,QWORD PTR [rsp]
    0x26f453f: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f4544: mov    rdi,rax
    0x26f4547: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f454c: mov    rbx,rax
    0x26f454f: xor    eax,eax
    0x26f4551: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f4556: lea    rsi,[rip+0x811ebe]        # 2f0641b <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x33b>
    0x26f455d: mov    edx,DWORD PTR [rsp+0x30]
    0x26f4561: mov    ecx,DWORD PTR [rsp+0x8]
    0x26f4565: mov    r8,r15
    0x26f4568: mov    r9,rbx
    0x26f456b: call   r14
    0x26f456e: lea    rdi,[rsp+0x40]
    0x26f4573: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4578: mov    r14,QWORD PTR [rsp+0x38]
    0x26f457d: jmp    26f4644
    0x26f4582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f4590: mov    rdi,r13
    0x26f4593: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f4598: mov    esi,DWORD PTR [r12]
    0x26f459c: mov    rdi,rax
    0x26f459f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f45a4: mov    QWORD PTR [rsp],rax
    0x26f45a8: test   rax,rax
    0x26f45ab: je     26f4644
    0x26f45b1: mov    rdi,rax
    0x26f45b4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f45b9: test   al,al
    0x26f45bb: jne    26f4644
    0x26f45c1: mov    rsi,QWORD PTR [rsp]
    0x26f45c5: lea    rdi,[rsp+0xf0]
    0x26f45cd: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f45d2: xor    esi,esi
    0x26f45d4: lea    rbp,[rsp+0x40]
    0x26f45d9: mov    rdi,rbp
    0x26f45dc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f45e1: mov    ebx,DWORD PTR [rsp+0x2c]
    0x26f45e5: lea    rdi,[rsp+0xf0]
    0x26f45ed: mov    rsi,rbp
    0x26f45f0: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f45f5: test   al,al
    0x26f45f7: je     26f463f
    0x26f45f9: mov    rdi,QWORD PTR [rsp]
    0x26f45fd: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f4602: test   rax,rax
    0x26f4605: je     26f463f
    0x26f4607: test   ebx,ebx
    0x26f4609: js     26f3794
    0x26f460f: mov    rdi,QWORD PTR [rsp]
    0x26f4613: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f4618: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f4620: mov    rsi,QWORD PTR [rsp+0x100]
    0x26f4628: mov    rdx,rax
    0x26f462b: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f4630: cmp    eax,ebx
    0x26f4632: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f4637: jge    26f3799
    0x26f463d: jmp    26f4644
    0x26f463f: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f4644: add    r12,0x4
    0x26f4648: cmp    r12,rbp
    0x26f464b: jne    26f4590
    0x26f4651: lea    rbp,[rsp+0x108]
    0x26f4659: mov    rdi,rbp
    0x26f465c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f4661: mov    rbx,rax
    0x26f4664: mov    rdi,rbp
    0x26f4667: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f466c: mov    rbp,rax
    0x26f466f: cmp    rbx,rbp
    0x26f4672: mov    r15,QWORD PTR [rsp+0x68]
    0x26f4677: je     26f4694
    0x26f4679: nop    DWORD PTR [rax+0x0]
    0x26f4680: mov    rsi,QWORD PTR [rbx]
    0x26f4683: mov    rdi,r15
    0x26f4686: call   1f3f740 <GameCore::AI::Operation::Operation::RemoveUnit(GameCore::Unit::Instance*)@plt>
    0x26f468b: add    rbx,0x8
    0x26f468f: cmp    rbp,rbx
    0x26f4692: jne    26f4680
    0x26f4694: lea    rdi,[rsp+0x108]
    0x26f469c: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f46a1: add    r14,0x118
    0x26f46a8: mov    QWORD PTR [rsp+0x38],r14
    0x26f46ad: mov    rax,QWORD PTR [rsp+0x128]
    0x26f46b5: cmp    r14,rax
    0x26f46b8: jne    26f3252
    0x26f46be: add    rsp,0x188
    0x26f46c5: pop    rbx
    0x26f46c6: pop    r12
    0x26f46c8: pop    r13
    0x26f46ca: pop    r14
    0x26f46cc: pop    r15
    0x26f46ce: pop    rbp
    0x26f46cf: ret
    0x26f46d0: mov    rbx,rax
    0x26f46d3: jmp    26f4789
    0x26f46d8: jmp    26f47f2
    0x26f46dd: jmp    26f47f2
    0x26f46e2: mov    rbx,rax
    0x26f46e5: jmp    26f4789
    0x26f46ea: jmp    26f47f2
    0x26f46ef: jmp    26f47f2
    0x26f46f4: jmp    26f47f2
    0x26f46f9: jmp    26f47f2
    0x26f46fe: mov    rbx,rax
    0x26f4701: jmp    26f4789
    0x26f4706: jmp    26f47f2
    0x26f470b: jmp    26f47f2
    0x26f4710: jmp    26f47f2
    0x26f4715: jmp    26f4786
    0x26f4717: jmp    26f4786
    0x26f4719: jmp    26f47f2
    0x26f471e: mov    rbx,rax
    0x26f4721: jmp    26f4789
    0x26f4723: jmp    26f47f2
    0x26f4728: jmp    26f47f2
    0x26f472d: jmp    26f47f2
    0x26f4732: jmp    26f47f2
    0x26f4737: mov    rbx,rax
    0x26f473a: jmp    26f4789
    0x26f473c: jmp    26f47f2
    0x26f4741: jmp    26f47f2
    0x26f4746: jmp    26f47f2
    0x26f474b: jmp    26f47f2
    0x26f4750: jmp    26f47f2
    0x26f4755: jmp    26f47f2
    0x26f475a: jmp    26f47f2
    0x26f475f: jmp    26f47f2
    0x26f4764: jmp    26f47f2
    0x26f4769: jmp    26f47f2
    0x26f476e: mov    rbx,rax
    0x26f4771: jmp    26f4789
    0x26f4773: jmp    26f47f2
    0x26f4775: jmp    26f47f2
    0x26f4777: mov    rbx,rax
    0x26f477a: lea    rdi,[rsp+0x40]
    0x26f477f: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26f4784: jmp    26f47f5
    0x26f4786: mov    rbx,rax
    0x26f4789: lea    rdi,[rsp+0x40]
    0x26f478e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4793: jmp    26f47f5
    0x26f4795: jmp    26f47f2
    0x26f4797: jmp    26f47f2
    0x26f4799: jmp    26f47f2
    0x26f479b: jmp    26f47c8
    0x26f479d: mov    rbx,rax
    0x26f47a0: jmp    26f47d8
    0x26f47a2: jmp    26f47c8
    0x26f47a4: jmp    26f47f2
    0x26f47a6: jmp    26f47f2
    0x26f47a8: mov    rbx,rax
    0x26f47ab: jmp    26f47b4
    0x26f47ad: jmp    26f47f2
    0x26f47af: jmp    26f47f2
    0x26f47b1: mov    rbx,rax
    0x26f47b4: lea    rdi,[rsp+0x40]
    0x26f47b9: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f47be: jmp    26f4802
    0x26f47c0: jmp    26f47f2
    0x26f47c2: jmp    26f47f2
    0x26f47c4: jmp    26f47f2
    0x26f47c6: jmp    26f47f2
    0x26f47c8: mov    rbx,rax
    0x26f47cb: lea    rdi,[rsp+0x90]
    0x26f47d3: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f47d8: lea    rdi,[rsp+0x40]
    0x26f47dd: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x26f47e2: jmp    26f47f5
    0x26f47e4: jmp    26f47f2
    0x26f47e6: jmp    26f47f2
    0x26f47e8: jmp    26f47f2
    0x26f47ea: jmp    26f47f2
    0x26f47ec: jmp    26f47f2
    0x26f47ee: jmp    26f47f2
    0x26f47f0: jmp    26f47f2
    0x26f47f2: mov    rbx,rax
    0x26f47f5: lea    rdi,[rsp+0x108]
    0x26f47fd: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4802: mov    rdi,rbx
    0x26f4805: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto* operation = currentTree.EditOperation();
    if (!operation || !protectionOwner(player)) return;
    const auto& map = *player.game->map;
    const auto& influence = player.GetInfluenceMap();
    const auto& target = operation->GetTargetPoint();
    const auto& fields = data.get<OperationProtectUnitsData>();
    const float fraction = protectionFraction(fields);
    const auto* range = fields.ProtectOutsideRange.Get();
    const int minimum = range ? *range : -1;
    if (!fields.EndangeredUnits || operation->m_teams.empty()) return;

    auto& roster = *player.EditUnits();
    auto& grants = *player.game->grants;
    auto& state = *player.game->commands->worlds.formation;
    const auto& cities = state.lifetime.world;
    const auto outside = [&](const Unit::Instance& unit) {
        return minimum < 0 || map.GetPlotDistance(target, unit.GetLocation()) >= minimum;
    };
    const auto retreat = [&](Unit::Instance& unit, bool swap, PlotCoord goal, int reserve) {
        const auto* formation = roster.movement.GetFormation(unit.GetID());
        const auto moves = FixedPointT<8>::FromRaw(formation->GetMovesRemaining());
        const auto* safest = influence.GetSafestMovePlotFor(&unit, moves, nullptr, swap, goal, reserve);
        player.roster->manager.SetProcessedTurn(unit.GetID(), true);
        return safest;
    };
    const auto moveTowardGoal = [&](Unit::Instance& unit, bool founder, int reserve) {
        const auto* safest = retreat(unit, founder, operation->GetTargetPoint(), reserve);
        const int layer = unit.GetLocationLayer(grants.occupants);
        if (!safest) return;
        const auto destination = safest->plot.GetLocation();
        auto& orders = state.operations(unit);
        protectionMove(orders, destination, layer);
        if (!orders.unit.GetMovesRemaining() || destination == unit.GetLocation())
            state.lifetime.FinishMoves(unit);
    };

    for (auto& team : *operation) {
        (void)team.GetStrengthAdvantage();
        for (auto id : team.GetEndangeredMembers()) {
            auto* unit = RecycledIDContainer<Unit::Instance>::Find(roster.units, id);
            if (!unit || !outside(*unit) || protectionBombard(*unit, grants) > 0) continue;
            const bool reserve = grants.GetExperience(*unit).can_promote && needsHealing(*unit, fraction);
            const bool founder = cities.founders.contains(unit->GetType());
            if ((founder && unit->GetLocation() == operation->GetTargetPoint()) ||
                unit->operations.IsDelayedDeath() || roster.movement.units.at(unit->GetID()).GetMovesRemaining() <= 0) continue;
            const auto* plot = unit->GetPlot(map);
            if (!plot || cities.plots.at(plot->index).city) continue;
            moveTowardGoal(*unit, founder, reserve);
        }

        std::optional<int> horizon;
        if (auto* game = Context::Globals::GetGame(); game && game->global_ai)
            horizon = game->GetGlobalAi().GetHorizon(ValueHorizon::SHORT);
        std::vector<Unit::Instance*> release;
        for (auto id : team) {
            auto* unit = RecycledIDContainer<Unit::Instance>::Find(roster.units, id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto key = unit->GetID();
            const auto& moving = roster.movement.units.at(key);
            if (moving.GetMovesRemaining() <= 0 || !unit->GetPlot(map) || !outside(*unit)) continue;
            const int layer = unit->GetLocationLayer(grants.occupants);
            const auto& tile = cities.plots.at(unit->GetPlot(map)->index);
            const bool exposed = moving.GetDomain() == 2 && tile.water &&
                !roster.movement.GetFormation(key)->IncludesUnitOfClass(grants, 3) &&
                influence.GetInfluence(unit->GetLocation()) > 0;
            if (!needsHealing(*unit, fraction) && !exposed) continue;

            promoteInOperation(player, *unit, horizon);
            if (protectionBombard(*unit, grants) > 0) continue;
            if (moving.GetDomain() == 0 && state.military(player.id).territory.GetDiplomaticTerritory(player.id, &tile) != 1) {
                release.push_back(unit);
                continue;
            }
            if (moving.GetDomain() == 2 && tile.water) {
                moveTowardGoal(*unit, false, 0);
                if (unit->operations.IsDelayedDeath()) continue;
            }
            auto& orders = state.operations(*unit);
            if (moving.CanMove()) protectionPillage(*unit, orders);
            if (unit->operations.IsDelayedDeath() || !moving.CanMove() || player.game->IsBarbarian(player.id)) continue;

            const auto owner = cities.plots.at(unit->GetPlot(map)->index).owner;
            if (owner != -1 && (!orders.moves || !orders.moves->placement_rules))
                throw std::logic_error("operation protection needs live war relations");
            if ((owner != -1 && orders.moves->placement_rules->IsAtWarWith(player.id, owner)) ||
                influence.GetInfluence(unit->GetLocation()) > 0) {
                const auto* safest = retreat(*unit, false, PlotCoord::Default(), 0);
                if (safest && safest->plot.GetLocation() != unit->GetLocation()) {
                    protectionMove(orders, safest->plot.GetLocation(), layer);
                    state.lifetime.FinishMoves(*unit);
                    if (unit->operations.IsDelayedDeath()) continue;
                }
            }
            orders.Add(Simulation::Fortify::IsFortifyable(moving)
                ? Unit::Operations::Fortify::MakeRequest(orders.context)
                : Unit::Operations::SkipTurn::MakeRequest(orders.context));
            player.roster->manager.SetProcessedTurn(key, true);
            state.lifetime.FinishMoves(*unit);
        }
        for (auto* unit : release) operation->RemoveUnit(unit);
    }
}

} // namespace GameCore::AI::BehaviorTree
