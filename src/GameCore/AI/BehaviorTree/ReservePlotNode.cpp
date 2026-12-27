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
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/BehaviorTree/ReservePlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dfd20
ACTION_STATE ReservePlotNode::Update(NodeData& data, ACTION_STATE, bool,
                                    const Player::Instance& owner, BehaviorTree& currentTree) {
    auto& myData = data.ReservePlot;
    if (owner.IsHuman())
        return ACTION_STATE::BT_SUCCESS;

    uint tag = myData.ReservationTag.Get()
        ? Utilities::MakeHash(myData.ReservationTag.Get()->c_str()) : 0;
    int value = myData.ReservationValue.Get() ? *myData.ReservationValue.Get() : 0;

    if (myData.CityId != 0 && myData.CityId != UINT32_MAX && myData.ReservedLoc >= 0) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (!pCity)
            return ACTION_STATE::BT_FAILURE;
        auto& ai = pCity->EditCityBuildAI();
        ai.ReleaseReservation(myData.ReservedLoc, currentTree.GetControlId());
    }

    if (!myData.PlotToCheck.Get() || !myData.PlotToCheck.Get()->IsValid())
        return ACTION_STATE::BT_SUCCESS;

    const auto* plot = Context::Globals::GetMap()->GetPlot(*myData.PlotToCheck.Get());
    if (!plot)
        return ACTION_STATE::BT_FAILURE;

    if (myData.ActualCity.Get() && owner.GetCities().Find(*myData.ActualCity.Get())) {
        myData.CityId = *myData.ActualCity.Get();
    } else {
        IdList cityList;
        owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
        if (cityList.size() == 0) {
            uint plotCity = plot->GetCityAttributes().GetOwningCity().GetID();
            if (plotCity == UINT32_MAX)
                return ACTION_STATE::BT_FAILURE;
            myData.CityId = plotCity;
        } else {
            myData.CityId = cityList.at(0);
        }
    }

    if (plot->GetCityAttributes().GetOwningCity().GetOwner() != owner.GetID())
        return ACTION_STATE::BT_ERROR;

    if (!owner.IsHuman()) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (pCity) {
            auto& ai = pCity->EditCityBuildAI();
            myData.ReservedLoc = ai.TryReservePlot(
                plot->GetLocation(), currentTree.GetControlId(), FixedPoint(value), tag);
            if (myData.ReservedLoc >= 0)
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26e00b0
void ReservePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
}

} // namespace GameCore::AI::BehaviorTree
