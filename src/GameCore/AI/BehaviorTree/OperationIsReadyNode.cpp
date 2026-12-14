#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fe440
ACTION_STATE OperationIsReadyNode::Update(NodeData&, ACTION_STATE, bool, const Player::Instance&,
                                           BehaviorTree& currentTree) {
    auto* operation = currentTree.EditOperation();
    if (!operation) return ACTION_STATE::BT_ERROR;
    return operation->IsReady() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

// XP2 pending 0x26fe470
const char * OperationIsReadyNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe470: push   rbx
    0x26fe471: mov    rbx,rcx
    0x26fe474: cmp    esi,0x1
    0x26fe477: lea    rax,[rip+0x889d58]        # 2f881d6 <GameSummaryRepository_CurrentVersion+0xb66>
    0x26fe47e: lea    rdx,[rip+0x87dbef]        # 2f7c074 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x804>
    0x26fe485: cmove  rdx,rax
    0x26fe489: lea    rsi,[rip+0x808c66]        # 2f070f6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0xf6>
    0x26fe490: xor    eax,eax
    0x26fe492: mov    rdi,rbx
    0x26fe495: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fe49a: mov    rdi,rbx
    0x26fe49d: pop    rbx
    0x26fe49e: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fe470);
}

// Linux XP2 RVA 0x26fe4b0
void OperationIsReadyNode::Execute(NodeData&, BehaviorTree& currentTree, Manager&, Player::Instance&) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree
