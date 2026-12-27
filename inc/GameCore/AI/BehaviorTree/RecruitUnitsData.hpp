#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::AI::BehaviorTree {

struct RecruitUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> OperationInProgress;
    GameCore::AI::BehaviorTree::SharedData<int> UnitContract;
    GameCore::AI::BehaviorTree::SharedData<const int> AllowedRange;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowCreation;
    GameCore::AI::BehaviorTree::SharedData<const int> RecruitValue;
    GameCore::AI::BehaviorTree::SharedData<const int> TimeLimit;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowStealing;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowLevying;
    int LastNumUnits;
    int CurNumUnits;
    bool RecruitedToReady;
    GameCore::UnitTypes UnitToMake;
};

} // namespace GameCore::AI::BehaviorTree
