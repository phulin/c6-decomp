#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsEvaluator.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5500
ACTION_STATE FindAvailableUnitNode::Update(NodeData& data, ACTION_STATE, bool,
    const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& request = data.get<FindUnitsData>();
    auto* needed = request.NeededUnits.Get();
    const bool upgrade = request.UpgradeableUnits.Get() && *request.UpgradeableUnits.Get();
    const auto* name = request.UnitTypeName.Get();
    const auto named = name ? tree.manager().grants->FindIndex(name->c_str()) : -1;
    constexpr auto priority = BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY;
    if (needed && needed->empty() && named != -1) needed->emplace_back(UnitTypes(named), -1, priority);
    if (!needed && named == -1 && !upgrade) return BT_ERROR;

    const auto* goal = request.GoalLocation.Get();
    const auto location = goal ? GameCore::PlotCoord::Copy(*goal) : GameCore::PlotCoord::Default();
    auto* operation = tree.EditOperation();
    if ((!needed || needed->empty()) && named == -1 && !upgrade) {
        if (auto* output = request.LocatedUnits.Get()) output->clear();
        return BT_SUCCESS;
    }

    auto& grants = *tree.manager().grants;
    const auto& control = owner.GetAiControlManager();
    std::vector<unsigned> ids;
    control.GetMyUnits(tree.GetControlId(), ids);
    bool found = false;
    auto match = [&](const Unit::Instance& unit) {
        auto record = [&] {
            found = true;
            if (auto* output = request.LocatedUnits.Get())
                output->emplace_back(unit.GetID(), -1, priority);
        };
        // XP2 records every matching row and checks the named type separately.
        if (needed)
            for (const auto& row : *needed)
                if (int(row.Item) == unit.GetType()) record();
        if (unit.GetType() == named) record();
    };
    for (auto id : ids) {
        auto* unit = grants.State(owner.GetID()).FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        match(*unit);
        if (upgrade && Unit::Upgrade::Manager::Get(*grants.game.components)->CanUpgrade(unit, true, nullptr))
            found = true;
    }

    UnitPriorityList list;
    if (needed) list.push_back(needed->data(), static_cast<unsigned>(needed->size()));
    FindUnitsEvaluator evaluator(list, location, upgrade, grants.game);
    if (!found || upgrade) {
        control.RecruitUnits(owner, grants, tree.GetRecruitPriority(), tree.GetControlId(),
                             &evaluator, tree.GetPresentValue().AsInt(), false);
        control.GetMyUnits(tree.GetControlId(), ids);
        for (auto id : ids) {
            auto* unit = grants.State(owner.GetID()).FindByID(id);
            if (!unit) continue;
            if (operation) operation->AssignToTeam(unit, 0);
            match(*unit);
            // The second pass accepts any resolved controlled unit in upgrade mode.
            if (upgrade && !ids.empty()) found = true;
        }
    }
    return found ? BT_SUCCESS : BT_FAILURE;
}

// XP2 pending 0x26d5ba0
const char * FindAvailableUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d5ba0: push   rbp
    0x26d5ba1: push   r15
    0x26d5ba3: push   r14
    0x26d5ba5: push   rbx
    0x26d5ba6: push   rax
    0x26d5ba7: mov    r15,rcx
    0x26d5baa: mov    ebp,esi
    0x26d5bac: mov    rbx,rdi
    0x26d5baf: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d5bb4: test   rax,rax
    0x26d5bb7: je     26d5bf0
    0x26d5bb9: mov    rdi,rbx
    0x26d5bbc: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d5bc1: mov    rdi,rax
    0x26d5bc4: call   1e1bc20 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5bc9: test   eax,eax
    0x26d5bcb: je     26d5c02
    0x26d5bcd: mov    rdi,rbx
    0x26d5bd0: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d5bd5: xor    esi,esi
    0x26d5bd7: mov    rdi,rax
    0x26d5bda: call   1e3cfc0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d5bdf: mov    r14d,DWORD PTR [rax]
    0x26d5be2: cmp    ebp,0x1
    0x26d5be5: jne    26d5c13
    0x26d5be7: lea    rsi,[rip+0x82f04e]        # 2f04c3c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6fc>
    0x26d5bee: jmp    26d5c1a
    0x26d5bf0: lea    rax,[rip+0x72715b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d5bf7: add    rsp,0x8
    0x26d5bfb: pop    rbx
    0x26d5bfc: pop    r14
    0x26d5bfe: pop    r15
    0x26d5c00: pop    rbp
    0x26d5c01: ret
    0x26d5c02: lea    rsi,[rip+0x82f053]        # 2f04c5c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x71c>
    0x26d5c09: mov    rdi,r15
    0x26d5c0c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d5c11: jmp    26d5c66
    0x26d5c13: lea    rsi,[rip+0x82f02a]        # 2f04c44 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x704>
    0x26d5c1a: mov    rdi,r15
    0x26d5c1d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d5c22: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d5c27: mov    rdi,rax
    0x26d5c2a: mov    esi,r14d
    0x26d5c2d: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x26d5c32: test   rax,rax
    0x26d5c35: je     26d5c57
    0x26d5c37: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d5c3c: mov    rdi,rax
    0x26d5c3f: mov    esi,r14d
    0x26d5c42: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d5c47: mov    rdi,rax
    0x26d5c4a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26d5c4f: mov    rdi,r15
    0x26d5c52: mov    rsi,rax
    0x26d5c55: jmp    26d5c61
    0x26d5c57: lea    rsi,[rip+0x82eff0]        # 2f04c4e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x70e>
    0x26d5c5e: mov    rdi,r15
    0x26d5c61: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d5c66: mov    rdi,r15
    0x26d5c69: add    rsp,0x8
    0x26d5c6d: pop    rbx
    0x26d5c6e: pop    r14
    0x26d5c70: pop    r15
    0x26d5c72: pop    rbp
    0x26d5c73: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d5ba0);
}

} // namespace GameCore::AI::BehaviorTree
