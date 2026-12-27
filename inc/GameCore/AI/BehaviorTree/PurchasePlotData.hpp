#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct PurchasePlotData {
    GameCore::AI::BehaviorTree::SharedData<const int> ActualCity;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Position;
    GameCore::AI::BehaviorTree::SharedData<int> Contract;
    GameCore::IDType PlotContract;
    bool MakeContract;
    GameCore::PlayerTypes ContractOwner;
};

} // namespace GameCore::AI::BehaviorTree
