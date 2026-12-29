#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtRunBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "au/GameCore/AI/BehaviorTree/RunBehaviorTreeNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26db330
ACTION_STATE RunBehaviorTreeNode::Update(NodeData & data, ACTION_STATE, bool runFromDeferred, const Player::Instance &,
                                         BehaviorTree & currentTree) {
    RunBehaviorTreeData & myData = data.RunBehaviorTree;
    if (runFromDeferred) return ACTION_STATE::BT_DEFERRED;
    if (!myData.BehaviorTreeName.Get()) return ACTION_STATE::BT_ERROR;

    const auto & treeName = *myData.BehaviorTreeName.Get();
    if (!myData.ChildTree && !myData.Initialized) {
        myData.ChildTree = currentTree.CreateChildTree(
            treeName, myData.BehaviorTreeDataTag.Get() ? myData.BehaviorTreeDataTag.Get()->c_str() : nullptr);
        myData.Initialized = true;
    }
    BehaviorTree * childTree = currentTree.GetChildTree(myData.ChildTree);
    if (!childTree) return ACTION_STATE::BT_ERROR;
    const ACTION_STATE state = childTree->GetActionState();
    if (state != ACTION_STATE::BT_READY || runFromDeferred) return state;
    childTree->Activate();
    return ACTION_STATE::BT_DEFERRED;
}

} // namespace GameCore::AI::BehaviorTree
