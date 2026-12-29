#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BuildFromCity.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/BehaviorTree/LockUnitsNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dd900
ACTION_STATE LockUnitsNode::Update(NodeData& data, ACTION_STATE, bool,
                                  const Player::Instance& owner, BehaviorTree& currentTree) {
    auto& myData = data.LockUnits;
    if (myData.Lock.Get()) {
        if (*myData.Lock.Get())
            currentTree.SetAllowRecruiting(false);
        else
            currentTree.SetAllowRecruiting(true);
    } else {
        currentTree.SetAllowRecruiting(false);
    }

    if (myData.SendReadySignal.Get() && *myData.SendReadySignal.Get()) {
        const auto* operation = currentTree.GetOperation();
        if (!operation)
            return ACTION_STATE::BT_ERROR;
        Context::Globals::GetGame()->GetSignals().OnAiBeginMilitaryOperation.Dispatch(
            owner, operation->GetEnemyPlayer(), operation->GetOpDef().OpName.c_str());
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree
