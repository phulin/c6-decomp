#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct CityPlotReservationInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::AI {

struct CityPlotInfo {
    GameCore::ResourceTypes Resource;
    GameCore::FeatureTypes Feature;
    GameCore::PlotCoord Location;
    short Neighbors[6];
    GameCore::FixedPoint * DistrictPresentValue;
    GameCore::FixedPoint * BuildingAdjacencyBonuses;
    GameCore::FixedPoint * ImprovementPresentValue;
    GameCore::FixedPoint * ProjectPresentValue;
    GameCore::FixedPoint * UnitPresentValue;
    GameCore::AI::CityPlotReservationInfo * Reservation;
    bool HasImprovement;
    bool HasDistrict;
    bool HasPillagedImprovement;
    bool FeatureRemovable;
    bool CanBuildImprovement;
    bool CanBuildDistrict;
    bool CanPlaceBuilding;
    bool CanPurchase;
    bool NeighborCanHaveDistrict;
    bool Revealed;
    bool Owned;
    bool Worked;
    // XP2 declaration 0x1fd5890
    CityPlotInfo();
};

} // namespace GameCore::AI
