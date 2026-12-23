#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/ContractData.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/Player/Instance.hpp"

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

    const int progress = static_cast<int>(contract->GetProgress());
    if (progress == 5) {
        if (blockChild && state <= ACTION_STATE::BT_FAILURE)
            state = ACTION_STATE::BT_RUNNING;
        return true;
    }

    if ((progress | 2) == 3) {
        if (pastLimit) {
            contract->FailContract();
            tree.RemoveContract(contract->GetId());
            contract.Release();
            state = state == ACTION_STATE::BT_RUNNING
                ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
        }
        if (blockChild && state == ACTION_STATE::BT_SUCCESS)
            state = ACTION_STATE::BT_RUNNING;
        return false;
    }

    if (progress == 7) {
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
    int contractTurnsRemaining = -1;
    if (myData.TurnsRemaining.Get())
        contractTurnsRemaining = *myData.TurnsRemaining.Get();
    if (turnLimit < 0 && contractTurnsRemaining < 0)
        return ACTION_STATE::BT_ERROR;

    const bool blockChildWhileRunning = myData.BlockWhileRunning.Get() == nullptr ||
        *myData.BlockWhileRunning.Get();
    decision.StartAt = decision.FirstChild;
    ACTION_STATE curState = ACTION_STATE::BT_READY;
    const int turnCount = myData.TurnsRunning;
    myData.TurnsRunning = static_cast<int>(static_cast<unsigned int>(turnCount) + 1);
    const bool pastTurnLimit = turnLimit >= 0 && turnCount >= turnLimit;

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
            hasContract = true;
            underRemainingTime |= contractTurnsRemaining >= 0 &&
                contract->TimeEstimate() >= 0 &&
                contract->TimeEstimate() < contractTurnsRemaining;
        }
    }

    if (myData.MultiContracts.Get()) {
        for (auto & contractId : *myData.MultiContracts.Get()) {
            Control::Handle contract = tree.GetContract(contractId.Item);
            resetTurnCount &= UpdateContract(contract, tree, pastTurnLimit,
                                             blockChildWhileRunning,
                                             contractTurnsRemaining >= 0, curState);
            if (contract != nullptr) {
                hasContract = true;
                underRemainingTime |= contractTurnsRemaining >= 0 &&
                    contract->TimeEstimate() >= 0 &&
                    contract->TimeEstimate() < contractTurnsRemaining;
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
    } else if (!blockChildWhileRunning) {
        curState = ACTION_STATE::BT_READY;
        decision.StartAt = decision.FirstChild;
        myData.TurnsRunning = 0;
    }

    if (curState == ACTION_STATE::BT_SUCCESS ||
        curState == ACTION_STATE::BT_FAILURE) {
        if (blockChildWhileRunning || curState == ACTION_STATE::BT_FAILURE)
            decision.StartAt = decision.Jump;
    } else if (blockChildWhileRunning &&
               (hasContract || curState == ACTION_STATE::BT_RUNNING)) {
        curState = ACTION_STATE::BT_RUNNING;
        decision.StartAt = decision.Jump;
    } else if (contractTurnsRemaining >= 0 && !underRemainingTime) {
        curState = ACTION_STATE::BT_RUNNING;
        decision.StartAt = decision.Jump;
    }

    return curState;
}

// Linux XP2 RVA 0x26daf90
unsigned int ContractManagerDecorator::ParentUpdate(ACTION_STATE & current,
                                                     ACTION_STATE child,
                                                     unsigned int,
                                                     NodeData & data,
                                                     DecisionState & decision) {
    ContractData & myData = data.Contracts;
    if (current == ACTION_STATE::BT_READY) current = child;
    if (myData.BlockWhileRunning.Get()) {
        myData.BlockWhileRunning.Get();
        current = std::max(current, child);
    }
    return current == ACTION_STATE::BT_READY ? 0 : decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
