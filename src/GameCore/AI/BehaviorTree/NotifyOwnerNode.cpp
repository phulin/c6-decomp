#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26b23b0
ACTION_STATE NotifyOwnerNode::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    return BT_SUCCESS;
}

// XP2 pending 0x26b23c0
const char * NotifyOwnerNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b23c0: lea    rax,[rip+0x74a98b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26b23c7: ret
    */
    xp2::unimplemented(0x26b23c0);
}

// Linux XP2 RVA 0x26b23d0
void NotifyOwnerNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager & manager, GameCore::Player::Instance & player) {
    const auto* extra = data.get<NotifyOwnerData>().ExtraData.Get();
    player.GetSignals().behavior_tree_notification.Emit(currentTree.GetTreeId(), extra ? *extra : 0);
}

} // namespace GameCore::AI::BehaviorTree
