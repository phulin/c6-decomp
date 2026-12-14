#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class CityPlotInfo {
public:
    // XP2 declaration 0x1fd5890
    CityPlotInfo();
    // XP2 declaration 0x1ff8e20
    CityPlotInfo(GameCore::AI::CityPlotInfo &&);
    // XP2 declaration 0x1ffb730
    CityPlotInfo(const GameCore::AI::CityPlotInfo &);
private:
    GameCore::ResourceTypes Resource;  // 0x0
    GameCore::FeatureTypes Feature;  // 0x4
    GameCore::PlotCoord Location;  // 0x8
    xp2::Type<"short[6]"> Neighbors;  // 0x10
    GameCore::FixedPoint * DistrictPresentValue;  // 0x20
    GameCore::FixedPoint * BuildingAdjacencyBonuses;  // 0x28
    GameCore::FixedPoint * ImprovementPresentValue;  // 0x30
    GameCore::FixedPoint * ProjectPresentValue;  // 0x38
    GameCore::FixedPoint * UnitPresentValue;  // 0x40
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

} // namespace xp2::GameCore::AI
