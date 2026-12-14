#include "xp2/GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26fe440
GameCore::AI::BehaviorTree::ACTION_STATE OperationIsReadyNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fe440: push   rax
    0x26fe441: mov    rdi,r8
    0x26fe444: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fe449: test   rax,rax
    0x26fe44c: je     26fe463
    0x26fe44e: mov    rdi,rax
    0x26fe451: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x26fe456: xor    al,0x1
    0x26fe458: movzx  eax,al
    0x26fe45b: lea    eax,[rax+rax*1]
    0x26fe45e: add    eax,0x1
    0x26fe461: pop    rcx
    0x26fe462: ret
    0x26fe463: mov    eax,0x4
    0x26fe468: pop    rcx
    0x26fe469: ret
    */
    xp2::unimplemented(0x26fe440);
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

// XP2 pending 0x26fe4b0
void OperationIsReadyNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe4b0: mov    rdi,rsi
    0x26fe4b3: jmp    1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    */
    xp2::unimplemented(0x26fe4b0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
