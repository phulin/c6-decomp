#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct ReservePlotData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToCheck;
    GameCore::AI::BehaviorTree::SharedData<const int> ActualCity;
    GameCore::AI::BehaviorTree::SharedData<const int> ReservationValue;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > ReservationTag;
    GameCore::IDType CityId;
    int ReservedLoc;
};

} // namespace GameCore::AI::BehaviorTree
