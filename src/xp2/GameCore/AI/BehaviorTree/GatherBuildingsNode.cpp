#include "xp2/GameCore/AI/BehaviorTree/GatherBuildingsNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26e4020
GameCore::AI::BehaviorTree::ACTION_STATE GatherBuildingsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26e4020: mov    eax,0x3
    0x26e4025: ret
    */
    xp2::unimplemented(0x26e4020);
}

// XP2 pending 0x26e4030
const char * GatherBuildingsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e4030: mov    rdi,rcx
    0x26e4033: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e4030);
}

} // namespace xp2::GameCore::AI::BehaviorTree
