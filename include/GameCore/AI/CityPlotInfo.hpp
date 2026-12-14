#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::AI {

class CityPlotInfo {
public:
    CityPlotInfo();
    // XP2 declaration 0x1ff8e20
    CityPlotInfo(GameCore::AI::CityPlotInfo &&);
    // XP2 declaration 0x1ffb730
    CityPlotInfo(const GameCore::AI::CityPlotInfo &);
    GameCore::ResourceTypes Resource;  // 0x0
    GameCore::FeatureTypes Feature;  // 0x4
    GameCore::PlotCoord Location;  // 0x8
    short Neighbors[6];  // 0x10
    FixedPointT<8> * DistrictPresentValue;  // 0x20
    FixedPointT<8> * BuildingAdjacencyBonuses;  // 0x28
    FixedPointT<8> * ImprovementPresentValue;  // 0x30
    FixedPointT<8> * ProjectPresentValue;  // 0x38
    FixedPointT<8> * UnitPresentValue;  // 0x40
    GameCore::AI::CityPlotReservationInfo * Reservation;  // 0x48
    bool HasImprovement;  // 0x50
    bool HasDistrict;  // 0x51
    bool HasPillagedImprovement;  // 0x52
    bool FeatureRemovable;  // 0x53
    bool CanBuildImprovement;  // 0x54
    bool CanBuildDistrict;  // 0x55
    bool CanPlaceBuilding;  // 0x56
    bool CanPurchase;  // 0x57
    bool NeighborCanHaveDistrict;  // 0x58
    bool Revealed;  // 0x59
    bool Owned;  // 0x5a
    bool Worked;  // 0x5b
};

} // namespace GameCore::AI
