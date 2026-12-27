#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct BarbarianRecruitData {
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;
    GameCore::AI::BehaviorTree::SharedData<const int> NumMelee;
    GameCore::AI::BehaviorTree::SharedData<const int> NumRanged;
    GameCore::AI::BehaviorTree::SharedData<const int> NumSiege;
    GameCore::AI::BehaviorTree::SharedData<const int> NumSupport;
    GameCore::AI::BehaviorTree::SharedData<const bool> RaidingParty;
};

} // namespace GameCore::AI::BehaviorTree
