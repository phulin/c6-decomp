#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26da700
unsigned int IntervalDecorator::Next(unsigned int current, const DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da710
ACTION_STATE IntervalDecorator::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    const auto& interval = data.get<IntervalData>();
    const auto* duration = interval.IntervalDuration.Get();
    if (!duration) return BT_ERROR;
    const int turn = currentTree.manager().currentTurn();
    const int next = static_cast<int>(static_cast<unsigned>(interval.LastGoodUpdate) + *duration);
    const bool skip = turn >= 2 && interval.LastGoodUpdate > 0 && next > turn;
    decision.StartAt = skip ? decision.Jump : decision.FirstChild;
    return skip ? BT_SUCCESS : BT_READY;
}

// Linux XP2 RVA 0x26da780
unsigned int IntervalDecorator::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision, const Manager& manager) {
    if (childState == BT_RUNNING) data.get<IntervalData>().LastGoodUpdate = manager.currentTurn();
    currentState = childState;
    return decision.Jump;
}

// XP2 pending 0x26da7c0
const char * IntervalDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da7c0: push   rbx
    0x26da7c1: mov    ebx,DWORD PTR [rdi+0x10]
    0x26da7c4: test   ebx,ebx
    0x26da7c6: jle    26da7e9
    0x26da7c8: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26da7cd: add    ebx,DWORD PTR [rax]
    0x26da7cf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da7d4: mov    rdi,rax
    0x26da7d7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da7dc: cmp    ebx,eax
    0x26da7de: jle    26da7e9
    0x26da7e0: lea    rax,[rip+0x8a24e0]        # 2f7ccc7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1457>
    0x26da7e7: pop    rbx
    0x26da7e8: ret
    0x26da7e9: lea    rax,[rip+0x722562]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26da7f0: pop    rbx
    0x26da7f1: ret
    */
    xp2::unimplemented(0x26da7c0);
}

} // namespace GameCore::AI::BehaviorTree
