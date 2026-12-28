#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "au/GameCore/AI/BehaviorTree/NotifyOwnerNode.cpp.h"

namespace GameCore::AI::BehaviorTree {



// Linux XP2 RVA 0x26b23d0
void NotifyOwnerNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    const NotifyOwnerData & myData = data.NotifyOwner;
    int extraData = 0;
    if (myData.ExtraData.Get() != nullptr) {
        extraData = *myData.ExtraData.Get();
    }
    player.GetSignals().BehaviorTreeNotification.Dispatch(currentTree.GetTreeId(), extraData);
}

} // namespace GameCore::AI::BehaviorTree
