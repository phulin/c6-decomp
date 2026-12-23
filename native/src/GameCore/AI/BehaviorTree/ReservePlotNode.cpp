#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dfd20
ACTION_STATE ReservePlotNode::Update(NodeData& data, ACTION_STATE, bool,
                                    const Player::Instance& owner, BehaviorTree& currentTree) {
    if (owner.IsHuman())
        return ACTION_STATE::BT_SUCCESS;

    auto& myData = data.ReservePlot;
    int value = 0;
    uint tag = 0;
    if (myData.ReservationTag.Get())
        tag = Utilities::MakeHash(myData.ReservationTag.Get()->c_str());

    if (myData.ReservationValue.Get())
        value = *myData.ReservationValue.Get();

    if (myData.CityId != 0 && myData.CityId != UINT32_MAX && myData.ReservedLoc >= 0) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (!pCity)
            return ACTION_STATE::BT_FAILURE;
        pCity->EditCityBuildAI().ReleaseReservation(myData.ReservedLoc, currentTree.GetControlId());
    }

    if (!myData.PlotToCheck.Get() || !myData.PlotToCheck.Get()->IsValid())
        return ACTION_STATE::BT_SUCCESS;

    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(*myData.PlotToCheck.Get());
    if (!plot)
        return ACTION_STATE::BT_FAILURE;

    if (myData.ActualCity.Get() && owner.GetCities().Find(*myData.ActualCity.Get())) {
        myData.CityId = *myData.ActualCity.Get();
    } else {
        IdList cityList;
        owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
        if (cityList.size()) {
            myData.CityId = cityList.at(0);
        } else {
            const auto plotCity = plot->GetCityAttributes().GetOwningCity();
            const IDType plotCityId = plotCity.GetID();
            if (plotCityId == UINT32_MAX)
                return ACTION_STATE::BT_FAILURE;
            myData.CityId = plotCityId;
        }
    }

    const auto plotCity = plot->GetCityAttributes().GetOwningCity();
    if (plotCity.GetOwner() != owner.GetID())
        return ACTION_STATE::BT_ERROR;
    if (owner.IsHuman())
        return ACTION_STATE::BT_FAILURE;

    auto* pCity = owner.GetCities().Find(myData.CityId);
    if (!pCity)
        return ACTION_STATE::BT_FAILURE;
    auto& ai = pCity->EditCityBuildAI();
    const PlotCoord location = plot->GetLocation();
    const IDType controlId = currentTree.GetControlId();
    myData.ReservedLoc = ai.TryReservePlot(location, controlId, FixedPoint(value), tag);
    if (myData.ReservedLoc < 0)
        return ACTION_STATE::BT_FAILURE;
    return static_cast<ACTION_STATE>((static_cast<uint>(myData.ReservedLoc) >> 30) | 1u);
}

// Linux XP2 RVA 0x26e00b0
void ReservePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
}

} // namespace GameCore::AI::BehaviorTree
