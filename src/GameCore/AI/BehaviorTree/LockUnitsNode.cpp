#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/LockUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/LockUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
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
