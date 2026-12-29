#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/BehaviorTree/ContractManagerDecorator.cpp.h"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da980
unsigned int ContractManagerDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da990
bool ContractManagerDecorator::UpdateContract(Control::Handle & contract,
                                               BehaviorTree & tree,
                                               bool pastLimit,
                                               bool blockChild,
                                               bool isCountdown,
                                               ACTION_STATE & state) {
    if (contract == nullptr) return true;

    using Progress = Control::Contract::ContractProgress;
    const Progress progress = contract->GetProgress();
    if (progress == Progress::CP_IN_PROGRESS) {
        if (blockChild)
            state = state == ACTION_STATE::BT_READY || state == ACTION_STATE::BT_SUCCESS ||
                    state == ACTION_STATE::BT_FAILURE ? ACTION_STATE::BT_RUNNING : state;
        return true;
    }

    if (progress == Progress::CP_CLAIMED || progress == Progress::CP_ACCEPTED) {
        if (pastLimit) {
            contract->FailContract();
            tree.RemoveContract(contract->GetId());
            contract.Release();
            state = state == ACTION_STATE::BT_RUNNING
                ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
        }
        if (blockChild)
            state = state == ACTION_STATE::BT_SUCCESS ? ACTION_STATE::BT_RUNNING : state;
        return false;
    }

    if (progress == Progress::CP_COMPLETED) {
        if (blockChild || isCountdown)
            state = std::max(state, ACTION_STATE::BT_SUCCESS);
        return true;
    }

    tree.RemoveContract(contract->GetId());
    contract.Release();
    state = std::max(state, ACTION_STATE::BT_FAILURE);
    return true;
}

// Linux XP2 RVA 0x26daae0
ACTION_STATE ContractManagerDecorator::Update(DecisionState & decision,
                                               NodeData & data,
                                               const Player::Instance &,
                                               BehaviorTree & tree) {
    ContractData & myData = data.Contracts;
    if ((!myData.Contract.Get() && !myData.MultiContracts.Get()) ||
        !myData.TurnsUntilRun.Get())
        return ACTION_STATE::BT_ERROR;

    int turnLimit = *myData.TurnsUntilRun.Get();
    int contractTurnsRemaining = myData.TurnsRemaining.Get() ? *myData.TurnsRemaining.Get() : -1;
    if (turnLimit < 0 && contractTurnsRemaining < 0)
        return ACTION_STATE::BT_ERROR;

    bool blockChildWhileRunning = myData.BlockWhileRunning.Get()
        ? *myData.BlockWhileRunning.Get() : true;
    decision.StartAt = decision.FirstChild;
    ACTION_STATE curState = ACTION_STATE::BT_READY;
    const int turnCount = myData.TurnsRunning;
    myData.TurnsRunning = static_cast<int>(static_cast<unsigned int>(turnCount) + 1);
    const bool pastTurnLimit = turnCount >= turnLimit && turnLimit >= 0;

    bool underRemainingTime = false;
    bool resetTurnCount = true;
    bool hasContract = false;

    if (myData.Contract.Get()) {
        int & contractId = *myData.Contract.Get();
        Control::Handle contract = tree.GetContract(contractId);
        resetTurnCount &= UpdateContract(contract, tree, pastTurnLimit,
                                         blockChildWhileRunning,
                                         contractTurnsRemaining >= 0, curState);
        if (contract != nullptr) {
            underRemainingTime |= contractTurnsRemaining >= 0 &&
                contract->TimeEstimate() >= 0 &&
                contract->TimeEstimate() < contractTurnsRemaining;
            hasContract = true;
        }
    }

    if (myData.MultiContracts.Get()) {
        for (auto & contractId : *myData.MultiContracts.Get()) {
            Control::Handle contract = tree.GetContract(contractId.Item);
            resetTurnCount &= UpdateContract(contract, tree, pastTurnLimit,
                                             blockChildWhileRunning,
                                             contractTurnsRemaining >= 0, curState);
            if (contract != nullptr) {
                underRemainingTime |= contractTurnsRemaining >= 0 &&
                    contract->TimeEstimate() >= 0 &&
                    contract->TimeEstimate() < contractTurnsRemaining;
                hasContract = true;
            }
        }
    }

    if (resetTurnCount)
        myData.TurnsRunning = 0;

    if (curState == ACTION_STATE::BT_FAILURE) {
        if (myData.Contract.Get()) {
            int & contractId = *myData.Contract.Get();
            Control::Handle contract = tree.GetContract(contractId);
            if (contract != nullptr)
                contract->FailContract();
        }
        if (myData.MultiContracts.Get()) {
            for (auto & contractId : *myData.MultiContracts.Get()) {
                Control::Handle contract = tree.GetContract(contractId.Item);
                if (contract != nullptr)
                    contract->FailContract();
            }
        }
        if (!blockChildWhileRunning && curState != ACTION_STATE::BT_FAILURE) {
            curState = ACTION_STATE::BT_READY;
            decision.StartAt = decision.FirstChild;
            myData.TurnsRunning = 0;
        }
    }

    if (curState == ACTION_STATE::BT_SUCCESS ||
        curState == ACTION_STATE::BT_FAILURE) {
        if (blockChildWhileRunning || curState == ACTION_STATE::BT_FAILURE)
            decision.StartAt = decision.Jump;
    } else if (blockChildWhileRunning &&
               (hasContract || curState == ACTION_STATE::BT_RUNNING)) {
        curState = ACTION_STATE::BT_RUNNING;
        decision.StartAt = decision.Jump;
    } else if (contractTurnsRemaining >= 0) {
        if (!underRemainingTime) {
            curState = ACTION_STATE::BT_RUNNING;
            decision.StartAt = decision.Jump;
        } else {
            curState = ACTION_STATE::BT_READY;
        }
    }

    return curState;
}

// Linux XP2 RVA 0x26daf90
unsigned int ContractManagerDecorator::ParentUpdate(ACTION_STATE & current,
                                                     ACTION_STATE child,
                                                     unsigned int,
                                                     NodeData & data,
                                                     DecisionState & decision) {
    if (current == ACTION_STATE::BT_READY) current = child;

    ContractData & myData = data.Contracts;
    if (myData.BlockWhileRunning.Get()) {
        myData.BlockWhileRunning.Get();
    }
    current = std::max(current, child);
    if (current != ACTION_STATE::BT_READY) return decision.Jump;
    return 0;
}

// Linux XP2 RVA 0x26daff0
const char* ContractManagerDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.Contracts;
    output.Empty();
    if (myData.Contract.Get()) {
        const int id = *myData.Contract.Get();
        const Control::Handle contract = currentTree.GetContract(id);
        if (id == 0 || id == -1 || !contract.get())
            output = "No contract,";
        else if (contract->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS)
            output.Format("Contract %d: running,", id);
        else
            output.Format("Contract %d: waiting %d of %d turns,", *myData.Contract.Get(), myData.TurnsRunning,
                          *myData.TurnsUntilRun.Get());
    }
    if (myData.MultiContracts.Get()) {
        ::String::Basic text;
        for (const auto& item : *myData.MultiContracts.Get()) {
            const Control::Handle contract = currentTree.GetContract(item.Item);
            if (!contract.get() || item.Item == 0 || item.Item == uint(-1))
                text = "No contract,";
            else if (contract->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS)
                text.Format("Contract %d: running,", item.Item);
            else
                text.Format("Contract %d: waiting %d of %d turns,", item.Item, myData.TurnsRunning,
                            *myData.TurnsUntilRun.Get());
            output += text;
        }
    }
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
