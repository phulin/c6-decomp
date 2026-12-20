#include "GameCore/City/Instance.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/OperationActors.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {

// The command world owns the bindings to the live district combat state.
// Resolve the occupied slot first so a stale generation uses the current ID.
Simulation::CityRangeAttack::District* attackSource(const std::optional<Simulation::CityCommandContext>& context,
        const City::Instance& city, const Simulation::DistrictWork& work) {
    if (!context || !context->district || &context->city != &city || !context->range_attack || !context->range_attack->district)
        return nullptr;
    auto* source = context->range_attack->district(*context->district);
    if (!source || source->key != *context->district || &source->city != &city ||
        &source->combat != work.defenses) return nullptr;
    return source->combat.CanAttack(source->OuterHP(), source->defenses.max_ranged_strength_trained,
                                    city.GetCombat()) ? source : nullptr;
}

} // namespace

// Linux XP2 RVA 0x26ddd40
ACTION_STATE CityAttackUnitsNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& state = data.get<CityAttackUnitsData>();
    if (!state.TagHash) {
        const auto* tag = state.PreferredTag.Get();
        state.TagHash = UINT32_MAX;
        if (tag && !tag->IsEmpty()) {
            const auto* type = Definitions::GetUnitAiTypeDefinitions().Find(Utilities::MakeHash(tag->c_str()));
            if (!type) throw std::logic_error("unknown City Attack unit AI type");
            state.TagHash = type->GetCollectionIndex();
        }
    }
    state.AttackedUnit = UnitTypes{-1};
    IdList cities;
    owner.GetAiControlManager().GetMyCities(tree.GetControlId(), cities);
    if (cities.empty()) return BT_FAILURE;
    if (cities.size() > 1) return BT_ERROR;
    const auto* city = Simulation::TeleportOperations::FindCity(*owner.GetCities(), cities.front());
    if (!city) return BT_ERROR;
    if (city->IsDelayedDeath()) return BT_FAILURE;
    const auto& districts = city->GetDistricts();
    for (auto id : districts) {
        const auto* work = districts.Find(id);
        if (!work || !work->defenses) continue;
        const auto* world = tree.manager().cityCommands;
        if (!world) {
            // City evaluation can precede command registration, including at founding.
            const auto* sites = districts.GetOwnerDistricts().sites;
            const auto values = sites && sites->city_defenses ? sites->city_defenses(*city) : Simulation::CityDefenses{};
            const int outer = city->GetCombat().GetOuterDefenseHitPoints(values, city->GetBuildings());
            if (work->defenses->CanAttack(outer, values.max_ranged_strength_trained, city->GetCombat()))
                return BT_SUCCESS;
            continue;
        }
        auto context = world->Resolve({PlayerTypes(city->GetOwner()), work->GetID(), Player::ComponentID::DISTRICT});
        if (attackSource(context, *city, *work)) return BT_SUCCESS;
    }
    return BT_FAILURE;
}

// XP2 pending 0x26ddee0
const char * CityAttackUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26ddee0: push   r14
    0x26ddee2: push   rbx
    0x26ddee3: push   rax
    0x26ddee4: mov    r14,rcx
    0x26ddee7: mov    rbx,rdi
    0x26ddeea: cmp    esi,0x3
    0x26ddeed: jne    26ddef8
    0x26ddeef: lea    rsi,[rip+0x8271a7]        # 2f0509d <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1dd>
    0x26ddef6: jmp    26ddf36
    0x26ddef8: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x26ddefc: je     26ddf2f
    0x26ddefe: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26ddf03: mov    esi,DWORD PTR [rbx+0x14]
    0x26ddf06: mov    rdi,rax
    0x26ddf09: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26ddf0e: mov    rdi,rax
    0x26ddf11: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26ddf16: mov    rcx,rax
    0x26ddf19: lea    rsi,[rip+0x8271a3]        # 2f050c3 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x203>
    0x26ddf20: xor    eax,eax
    0x26ddf22: mov    rdi,r14
    0x26ddf25: mov    rdx,rcx
    0x26ddf28: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26ddf2d: jmp    26ddf3e
    0x26ddf2f: lea    rsi,[rip+0x827175]        # 2f050ab <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1eb>
    0x26ddf36: mov    rdi,r14
    0x26ddf39: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26ddf3e: mov    rdi,r14
    0x26ddf41: add    rsp,0x8
    0x26ddf45: pop    rbx
    0x26ddf46: pop    r14
    0x26ddf48: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26ddee0);
}

// Linux XP2 RVA 0x26ddf50
void CityAttackUnitsNode::Execute(NodeData& data, BehaviorTree& tree, Manager& manager, Player::Instance& player) {
    const auto& actor = player.game->GetConfiguration(player.GetID());
    if (actor.IsHuman() || !Simulation::operationNpc(actor)) return;
    IdList cities;
    player.GetAiControlManager().GetMyCities(tree.GetControlId(), cities);
    if (cities.empty()) return;
    const auto* city = Simulation::TeleportOperations::FindCity(*player.GetCities(), cities.front());
    if (!city) return;
    const auto& targets = player.GetTargets();
    const auto& districts = city->GetDistricts();
    auto& state = data.get<CityAttackUnitsData>();
    for (auto id : districts) {
        const auto* work = districts.Find(id);
        if (!work || work->IsMarkedForDelete() || !work->defenses) continue;
        const auto* world = manager.cityCommands;
        if (!world || !world->transfers.lifetime) throw std::logic_error("City Attack requires live command and unit managers");
        auto context = world->Resolve({PlayerTypes(city->GetOwner()), work->GetID(), Player::ComponentID::DISTRICT});
        auto* source = attackSource(context, *city, *work);
        if (!source) continue;
        const auto& attacks = *context->range_attack;
        const auto& map = attacks.placement.map();
        const int range = source->GetAttackRange();
        const auto origin = source->location;
        const auto low = targets.resolve("TARGET_LOW_PRIORITY_UNIT");
        const auto high = targets.resolve("TARGET_HIGH_PRIORITY_UNIT");
        auto candidates = targets.GetTargetList().Filter([&](const AiTarget& target) {
            return target.TargetType >= low && target.TargetType <= high &&
                   map.GetPlotDistance(origin, target.Location) <= range;
        });

        bool preferred = false, lethal = false;
        int bestDamage = 0, bestTotal = 0;
        PlotCoord destination;
        for (const auto& target : candidates) {
            auto* unit = world->transfers.lifetime->EditUnit(target.TargetId);
            if (!unit || unit->operations.IsDelayedDeath() || unit->health.delayed_death) continue;
            bool matches = false;
            if (state.TagHash != UINT32_MAX) {
                const auto& production = player.GetGrandStrategicAI().GetUnitProduction();
                matches = production.HasUnitAiType(UnitTypes(unit->GetType()), UnitAITypes(state.TagHash));
            }
            if (preferred && !matches) continue;
            if (!attacks.sight.CanSeePlot(nullptr, player.GetID(), range, origin, target.Location)) continue;
            Simulation::CityRangeAttack::Results preview;
            preview.type = Simulation::CityRangeAttack::ranged;
            preview.district = source;
            preview.unit = unit;
            preview.location = unit->GetLocation();
            attacks.GenerateCombatResults(&preview, true, true);
            const int damage = preview.defender.damage_to;
            const int total = int(unsigned(unit->health.damage) + unsigned(damage));
            const bool kills = total >= unit->health.max_damage;
            // Preference and lethality only exclude later candidates. Even a
            // newly preferred or lethal hit must strictly improve total damage.
            if ((lethal && !kills) || total <= bestTotal) continue;
            destination = unit->GetLocation();
            state.AttackedUnit = UnitTypes(unit->GetType());
            bestDamage = damage;
            bestTotal = total;
            lethal = kills;
            preferred = matches;
        }
        if (bestDamage <= 0) continue;
        Simulation::CityCommandRequests::Request request;
        if (!City::Commands::RangeAttack::MakeRequest(world->handlers, destination, request)) continue;
        const auto commands = world->Manager(*context);
        const auto order = request.Decode(&map);
        if (commands.CanStart(order, false, nullptr)) commands.Start(order);
    }
}

} // namespace GameCore::AI::BehaviorTree
