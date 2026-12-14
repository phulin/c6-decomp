#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ec0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f4ec0: push   rbp
    0x26f4ec1: push   r15
    0x26f4ec3: push   r14
    0x26f4ec5: push   r12
    0x26f4ec7: push   rbx
    0x26f4ec8: sub    rsp,0x20
    0x26f4ecc: mov    r15,rdx
    0x26f4ecf: mov    r14,rsi
    0x26f4ed2: mov    rdi,r15
    0x26f4ed5: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f4eda: mov    rbx,rax
    0x26f4edd: mov    rdi,rbx
    0x26f4ee0: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f4ee5: mov    ebp,0x1
    0x26f4eea: test   al,al
    0x26f4eec: jne    26f4fb5
    0x26f4ef2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4ef7: mov    rbp,rax
    0x26f4efa: mov    rax,QWORD PTR [rbp+0x0]
    0x26f4efe: mov    r12,QWORD PTR [rax+0x78]
    0x26f4f02: mov    rdi,rbx
    0x26f4f05: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f4f0a: mov    rdi,rbp
    0x26f4f0d: mov    rsi,rax
    0x26f4f10: call   r12
    0x26f4f13: mov    rbp,rax
    0x26f4f16: mov    rax,QWORD PTR [rbp+0x0]
    0x26f4f1a: mov    rdi,rbp
    0x26f4f1d: call   QWORD PTR [rax+0x38]
    0x26f4f20: mov    rdi,rax
    0x26f4f23: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26f4f28: mov    ebx,eax
    0x26f4f2a: mov    rdi,rbp
    0x26f4f2d: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x26f4f32: test   al,al
    0x26f4f34: jne    26f4f69
    0x26f4f36: mov    ebp,0x3
    0x26f4f3b: cmp    ebx,0xffffffff
    0x26f4f3e: je     26f4fb5
    0x26f4f40: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26f4f45: mov    rdi,rax
    0x26f4f48: mov    esi,ebx
    0x26f4f4a: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26f4f4f: mov    rbx,rsp
    0x26f4f52: mov    rdi,rbx
    0x26f4f55: mov    rsi,rax
    0x26f4f58: call   1e3e270 <GameCore::Definition::District::IsZOC() const@plt>
    0x26f4f5d: mov    rdi,rbx
    0x26f4f60: call   1f54f20 <GameCore::Optional<bool>::operator!() const@plt>
    0x26f4f65: test   al,al
    0x26f4f67: jne    26f4fb5
    0x26f4f69: lea    rdi,[rsp+0x8]
    0x26f4f6e: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f4f73: mov    rdi,r14
    0x26f4f76: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f4f7b: mov    rbx,rax
    0x26f4f7e: mov    rdi,r15
    0x26f4f81: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f4f86: lea    rdx,[rsp+0x8]
    0x26f4f8b: mov    rdi,rbx
    0x26f4f8e: mov    esi,eax
    0x26f4f90: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f4f95: lea    rbx,[rsp+0x8]
    0x26f4f9a: mov    rdi,rbx
    0x26f4f9d: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f4fa2: xor    ebp,ebp
    0x26f4fa4: test   eax,eax
    0x26f4fa6: sete   bpl
    0x26f4faa: or     ebp,0x2
    0x26f4fad: mov    rdi,rbx
    0x26f4fb0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4fb5: mov    eax,ebp
    0x26f4fb7: add    rsp,0x20
    0x26f4fbb: pop    rbx
    0x26f4fbc: pop    r12
    0x26f4fbe: pop    r14
    0x26f4fc0: pop    r15
    0x26f4fc2: pop    rbp
    0x26f4fc3: ret
    0x26f4fc4: mov    rbx,rax
    0x26f4fc7: lea    rdi,[rsp+0x8]
    0x26f4fcc: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4fd1: mov    rdi,rbx
    0x26f4fd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!config.IsMinor() && config.level != Simulation::Initialization::barbarian) return BT_FAILURE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    const auto* point = owner.game->map->GetPlot(operation->GetTargetPoint());
    const auto* sites = owner.GetTargets().sites_;
    if (!sites || !point) return BT_FAILURE;
    const auto& yields = sites->terrain.builder.yields;
    const auto& plot = yields.plots.at(yields.map.GetPlotIndex(point->location));
    const int type = plot.GetDistrictType();
    if (!plot.IsCity(yields.defs)) {
        if (type == -1) return BT_FAILURE;
        // Optional<bool>::operator! at 0x26f91c0 tests presence, including an explicit false.
        const auto* district = Definitions::GetDistrictDefinitions().At(unsigned(type));
        if (!district || !district->IsZOC().has_value()) return BT_FAILURE;
    }
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    return units.empty() ? BT_FAILURE : BT_RUNNING;
}

// XP2 pending 0x26f4fe0
const char * OperationAttackCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4fe0: mov    rdi,rcx
    0x26f4fe3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f4fe0);
}

// Linux XP2 RVA 0x26f4ff0
void OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f4ff0: push   rbp
    0x26f4ff1: push   r15
    0x26f4ff3: push   r14
    0x26f4ff5: push   r13
    0x26f4ff7: push   r12
    0x26f4ff9: push   rbx
    0x26f4ffa: sub    rsp,0xc8
    0x26f5001: mov    r12,rcx
    0x26f5004: mov    rdi,rsi
    0x26f5007: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f500c: mov    r15,rax
    0x26f500f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f5014: mov    r13,rax
    0x26f5017: mov    rdi,r12
    0x26f501a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f501f: test   al,al
    0x26f5021: jne    26f53bd
    0x26f5027: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f502c: mov    rcx,QWORD PTR [rax]
    0x26f502f: mov    esi,0x52137a3f
    0x26f5034: mov    rdi,rax
    0x26f5037: call   QWORD PTR [rcx+0x48]
    0x26f503a: mov    QWORD PTR [rsp+0x8],rax
    0x26f503f: mov    rdi,r15
    0x26f5042: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f5047: mov    rbx,rax
    0x26f504a: mov    rdi,r15
    0x26f504d: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f5052: mov    r14,rax
    0x26f5055: cmp    rbx,r14
    0x26f5058: je     26f53bd
    0x26f505e: lea    rbp,[rsp+0x60]
    0x26f5063: mov    QWORD PTR [rsp+0x30],r14
    0x26f5068: mov    rdi,rbp
    0x26f506b: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f5070: mov    rdi,rbx
    0x26f5073: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26f5078: mov    esi,eax
    0x26f507a: mov    rdi,rbp
    0x26f507d: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f5082: mov    rdi,rbx
    0x26f5085: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f508a: mov    rbp,rax
    0x26f508d: mov    rdi,rbx
    0x26f5090: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f5095: mov    r14,rax
    0x26f5098: mov    QWORD PTR [rsp+0x38],rbx
    0x26f509d: cmp    rbp,r14
    0x26f50a0: je     26f5109
    0x26f50a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f50b0: mov    rdi,r12
    0x26f50b3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f50b8: mov    esi,DWORD PTR [rbp+0x0]
    0x26f50bb: mov    rdi,rax
    0x26f50be: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f50c3: mov    rbx,rax
    0x26f50c6: test   rbx,rbx
    0x26f50c9: je     26f5100
    0x26f50cb: mov    rdi,rbx
    0x26f50ce: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f50d3: test   al,al
    0x26f50d5: jne    26f5100
    0x26f50d7: mov    rdi,rbx
    0x26f50da: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f50df: test   al,al
    0x26f50e1: je     26f5100
    0x26f50e3: mov    QWORD PTR [rsp+0x78],rbx
    0x26f50e8: lea    rdi,[rsp+0x60]
    0x26f50ed: lea    rsi,[rsp+0x78]
    0x26f50f2: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26f50f7: nop    WORD PTR [rax+rax*1+0x0]
    0x26f5100: add    rbp,0x4
    0x26f5104: cmp    r14,rbp
    0x26f5107: jne    26f50b0
    0x26f5109: mov    rdi,r15
    0x26f510c: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5111: mov    rbx,rax
    0x26f5114: mov    rdi,r12
    0x26f5117: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f511c: mov    rdi,rax
    0x26f511f: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26f5124: mov    rbp,rax
    0x26f5127: mov    QWORD PTR [rsp+0xb0],r13
    0x26f512f: lea    rdi,[rsp+0xb8]
    0x26f5137: mov    rsi,rbx
    0x26f513a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f513f: mov    DWORD PTR [rsp+0xc0],0x3
    0x26f514a: lea    rdi,[rsp+0x78]
    0x26f514f: mov    rsi,rbp
    0x26f5152: lea    rdx,[rsp+0xb0]
    0x26f515a: call   26f5430 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0>(GameCore::AI::BehaviorTree::OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0) const>
    0x26f515f: lea    rbx,[rsp+0x98]
    0x26f5167: mov    rdi,rbx
    0x26f516a: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f516f: mov    rdi,r12
    0x26f5172: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f5177: xor    r8d,r8d
    0x26f517a: mov    r9d,0x1
    0x26f5180: mov    rdi,rax
    0x26f5183: lea    rsi,[rsp+0x60]
    0x26f5188: lea    rdx,[rsp+0x78]
    0x26f518d: mov    rcx,rbx
    0x26f5190: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26f5195: mov    QWORD PTR [rsp+0x28],r13
    0x26f519a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f519f: mov    rdi,rax
    0x26f51a2: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f51a7: mov    DWORD PTR [rsp+0x14],eax
    0x26f51ab: mov    QWORD PTR [rsp+0x18],r12
    0x26f51b0: mov    QWORD PTR [rsp+0x20],r15
    0x26f51b5: mov    rdi,rbx
    0x26f51b8: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f51bd: mov    r12,rax
    0x26f51c0: mov    rdi,rbx
    0x26f51c3: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f51c8: mov    QWORD PTR [rsp+0x58],rax
    0x26f51cd: cmp    r12,rax
    0x26f51d0: je     26f52dc
    0x26f51d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26f51e0: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f51e6: je     26f52cd
    0x26f51ec: mov    eax,DWORD PTR [r12+0x2c]
    0x26f51f1: test   eax,eax
    0x26f51f3: js     26f52cd
    0x26f51f9: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f51fe: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f5203: mov    rbx,rax
    0x26f5206: mov    rdi,r12
    0x26f5209: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f520e: mov    rdi,rbx
    0x26f5211: mov    esi,eax
    0x26f5213: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f5218: mov    rbx,rax
    0x26f521b: mov    rax,QWORD PTR [rsp+0x8]
    0x26f5220: mov    rax,QWORD PTR [rax]
    0x26f5223: mov    rax,QWORD PTR [rax+0x10]
    0x26f5227: mov    QWORD PTR [rsp+0x50],rax
    0x26f522c: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f5231: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f5236: mov    r14d,eax
    0x26f5239: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f523e: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5243: mov    rdi,rax
    0x26f5246: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f524b: mov    rbp,rax
    0x26f524e: mov    rdi,rbx
    0x26f5251: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f5256: mov    rdi,rax
    0x26f5259: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f525e: mov    r13,rax
    0x26f5261: mov    rdi,rbx
    0x26f5264: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5269: mov    r15d,DWORD PTR [rax]
    0x26f526c: mov    rdi,rbx
    0x26f526f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5274: mov    eax,DWORD PTR [rax+0x4]
    0x26f5277: mov    QWORD PTR [rsp+0x48],rax
    0x26f527c: mov    eax,DWORD PTR [r12+0x10]
    0x26f5281: mov    QWORD PTR [rsp+0x40],rax
    0x26f5286: mov    ebx,DWORD PTR [r12+0x14]
    0x26f528b: mov    r10d,DWORD PTR [r12+0x18]
    0x26f5290: mov    r11d,DWORD PTR [r12+0x1c]
    0x26f5295: mov    eax,0x0
    0x26f529a: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f529f: lea    rsi,[rip+0x8111dc]        # 2f06482 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x3a2>
    0x26f52a6: mov    edx,DWORD PTR [rsp+0x14]
    0x26f52aa: mov    ecx,r14d
    0x26f52ad: mov    r8,rbp
    0x26f52b0: mov    r9,r13
    0x26f52b3: push   r11
    0x26f52b5: push   r10
    0x26f52b7: push   rbx
    0x26f52b8: push   QWORD PTR [rsp+0x58]
    0x26f52bc: push   QWORD PTR [rsp+0x68]
    0x26f52c0: push   r15
    0x26f52c2: call   QWORD PTR [rsp+0x80]
    0x26f52c9: add    rsp,0x30
    0x26f52cd: add    r12,0x38
    0x26f52d1: cmp    QWORD PTR [rsp+0x58],r12
    0x26f52d6: jne    26f51e0
    0x26f52dc: mov    r12,QWORD PTR [rsp+0x18]
    0x26f52e1: mov    rdi,r12
    0x26f52e4: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f52e9: mov    rdi,rax
    0x26f52ec: lea    rbp,[rsp+0x98]
    0x26f52f4: mov    rsi,rbp
    0x26f52f7: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26f52fc: mov    r15,QWORD PTR [rsp+0x20]
    0x26f5301: mov    rdi,r15
    0x26f5304: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f5309: mov    rbx,rax
    0x26f530c: mov    rdi,r15
    0x26f530f: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f5314: cmp    rbx,rax
    0x26f5317: je     26f5359
    0x26f5319: mov    rdi,rbp
    0x26f531c: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5321: lea    rdi,[rsp+0x78]
    0x26f5326: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f532b: lea    rbp,[rsp+0x60]
    0x26f5330: mov    rdi,rbp
    0x26f5333: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5338: mov    rbx,QWORD PTR [rsp+0x38]
    0x26f533d: add    rbx,0x118
    0x26f5344: mov    r14,QWORD PTR [rsp+0x30]
    0x26f5349: cmp    rbx,r14
    0x26f534c: mov    r13,QWORD PTR [rsp+0x28]
    0x26f5351: jne    26f5068
    0x26f5357: jmp    26f53bd
    0x26f5359: mov    rax,QWORD PTR [rsp+0x8]
    0x26f535e: mov    rax,QWORD PTR [rax]
    0x26f5361: mov    r14,QWORD PTR [rax+0x10]
    0x26f5365: mov    rdi,r12
    0x26f5368: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f536d: mov    ebx,eax
    0x26f536f: mov    rdi,r15
    0x26f5372: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5377: mov    rdi,rax
    0x26f537a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f537f: mov    rbp,rax
    0x26f5382: lea    rsi,[rip+0x811140]        # 2f064c9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x3e9>
    0x26f5389: xor    eax,eax
    0x26f538b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5390: mov    edx,DWORD PTR [rsp+0x14]
    0x26f5394: mov    ecx,ebx
    0x26f5396: mov    r8,rbp
    0x26f5399: call   r14
    0x26f539c: lea    rdi,[rsp+0x98]
    0x26f53a4: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f53a9: lea    rdi,[rsp+0x78]
    0x26f53ae: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f53b3: lea    rdi,[rsp+0x60]
    0x26f53b8: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f53bd: add    rsp,0xc8
    0x26f53c4: pop    rbx
    0x26f53c5: pop    r12
    0x26f53c7: pop    r13
    0x26f53c9: pop    r14
    0x26f53cb: pop    r15
    0x26f53cd: pop    rbp
    0x26f53ce: ret
    0x26f53cf: jmp    26f5402
    0x26f53d1: jmp    26f5402
    0x26f53d3: mov    rbx,rax
    0x26f53d6: jmp    26f5412
    0x26f53d8: mov    rbx,rax
    0x26f53db: jmp    26f541c
    0x26f53dd: mov    rbx,rax
    0x26f53e0: jmp    26f541c
    0x26f53e2: mov    rbx,rax
    0x26f53e5: jmp    26f541c
    0x26f53e7: mov    rbx,rax
    0x26f53ea: jmp    26f541c
    0x26f53ec: jmp    26f5402
    0x26f53ee: mov    rbx,rax
    0x26f53f1: jmp    26f541c
    0x26f53f3: mov    rbx,rax
    0x26f53f6: jmp    26f541c
    0x26f53f8: mov    rbx,rax
    0x26f53fb: jmp    26f541c
    0x26f53fd: mov    rbx,rax
    0x26f5400: jmp    26f541c
    0x26f5402: mov    rbx,rax
    0x26f5405: lea    rdi,[rsp+0x98]
    0x26f540d: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5412: lea    rdi,[rsp+0x78]
    0x26f5417: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f541c: lea    rdi,[rsp+0x60]
    0x26f5421: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5426: mov    rdi,rbx
    0x26f5429: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto* operation = currentTree.GetOperation();
    const auto& config = player.game->GetConfiguration(player.id);
    if (!operation || config.IsHuman() ||
        (!config.IsMinor() && config.level != Simulation::Initialization::barbarian)) return;
    const auto& map = *player.game->map;
    for (const auto& team : *operation) {
        Tactical::UnitList units;
        units.reserve(team.size());
        for (auto id : team) {
            const auto* roster = player.GetUnits();
            const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(roster->units, id);
            if (unit && !unit->operations.IsDelayedDeath() && roster->movement.units.at(unit->GetID()).CanMove())
                units.push_back(unit);
        }
        const auto center = operation->GetTargetPoint();
        const auto& targets = player.GetTargets();
        const auto& all = targets.GetTargetList();
        // Filter 0x26f5430 copies before testing. The predicate at 0x26f8460
        // uses plot distance, including the map's wrapping rules.
        TargetList nearby;
        nearby.reserve(all.size());
        if (all.size()) {
            const auto district = targets.resolve("TARGET_ENEMY_COMBAT_DISTRICT");
            for (auto candidate : all)
                if (candidate.TargetType == district && map.GetPlotDistance(candidate.Location, center) < 4)
                    nearby.push_back(candidate);
        }
        CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(units, nearby, orders, false, true);
        player.GetTacticalAI().ExecuteAttack(orders);
        if (operation->begin() == operation->end()) break;
    }
}

} // namespace GameCore::AI::BehaviorTree
