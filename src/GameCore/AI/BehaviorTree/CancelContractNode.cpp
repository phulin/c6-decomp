#include "GameCore/AI/BehaviorTree/CancelContractNode.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "au/GameCore/AI/BehaviorTree/CancelContractNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dd7b0
ACTION_STATE CancelContractNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance &, BehaviorTree &) {
    CancelContractData & myData = data.CancelContract;
    if (myData.ContractId.Get()) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26dd890
void CancelContractNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance &) {
    CancelContractData & myData = data.CancelContract;
    int & contractId = *myData.ContractId.Get();
    auto contract = currentTree.GetContract(contractId);
    if (contract != nullptr) contract->CancelContract();
}

} // namespace GameCore::AI::BehaviorTree
