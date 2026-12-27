#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct CancelContractData {
    GameCore::AI::BehaviorTree::SharedData<int> ContractId;
};

} // namespace GameCore::AI::BehaviorTree
