#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct DiplomacyData {
    GameCore::AI::BehaviorTree::SharedData<const bool> DesiresDenouncement;
    GameCore::AI::BehaviorTree::SharedData<const bool> HasDenounced;
    GameCore::AI::BehaviorTree::SharedData<const bool> DesiresWarDeclaration;
    GameCore::AI::BehaviorTree::SharedData<const bool> IsAtWar;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    GameCore::AI::BehaviorTree::SharedData<int> Contract;
};

} // namespace GameCore::AI::BehaviorTree
