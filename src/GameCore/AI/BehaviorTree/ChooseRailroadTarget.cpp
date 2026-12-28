#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/ChooseRailroadTarget.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "au/GameCore/AI/BehaviorTree/ChooseRailroadTarget.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d4c80
ACTION_STATE ChooseRailroadTarget::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                          BehaviorTree & currentTree) {
    CityBuildRailroadData & myData = data.CityBuildRailroad;
    if (!myData.OriginCity) {
        const GameModifierAnalysis & trigger = currentTree.GetTrigger();
        if (!trigger.City || trigger.CityId.IsInvalid()) return ACTION_STATE::BT_ERROR;
        myData.OriginCity = trigger.City->GetID();
        myData.DestinationCity = trigger.CityId.GetID();
    }
    PlotCoord * nextPlot = myData.NextPlot.Get();
    if (!nextPlot) return ACTION_STATE::BT_ERROR;

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;

    const ::GameCore::Trade::Manager & trade = ::GameCore::Trade::Manager::Get();
    const Map::Instance * map = Context::Globals::GetMap();
    const ::GameCore::Trade::PlotIndexArray * path =
        trade.GetExistingPath(Player::CityID(owner.GetID(), myData.OriginCity),
                              Player::CityID(owner.GetID(), myData.DestinationCity));
    if (!path) return ACTION_STATE::BT_FAILURE;

    for (const int & plotIndex : *path) {
        const Map::Plot::Instance * plot = map->GetPlot(plotIndex);
        if (static_cast<int>(plot->GetRouteType()) < 4) {
            *nextPlot = plot->GetLocation();
            return ACTION_STATE::BT_RUNNING;
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree
