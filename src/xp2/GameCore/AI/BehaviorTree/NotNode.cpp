#include "xp2/GameCore/AI/BehaviorTree/NotNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26da2f0
GameCore::AI::BehaviorTree::ACTION_STATE NotNode::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26da2f0: xor    eax,eax
    0x26da2f2: ret
    */
    xp2::unimplemented(0x26da2f0);
}

// XP2 pending 0x26da300
unsigned int NotNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da300: lea    eax,[rsi-0x1]
    0x26da303: cmp    esi,0x3
    0x26da306: mov    ecx,0x1
    0x26da30b: cmovne ecx,esi
    0x26da30e: cmp    eax,0x2
    0x26da311: mov    eax,0x3
    0x26da316: cmovae eax,ecx
    0x26da319: mov    DWORD PTR [rdi],eax
    0x26da31b: mov    eax,DWORD PTR [r8+0x4]
    0x26da31f: ret
    */
    xp2::unimplemented(0x26da300);
}

} // namespace xp2::GameCore::AI::BehaviorTree
