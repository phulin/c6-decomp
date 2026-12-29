#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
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
