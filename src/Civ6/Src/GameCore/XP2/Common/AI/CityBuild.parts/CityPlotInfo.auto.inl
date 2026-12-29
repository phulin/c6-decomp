#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
namespace GameCore::AI {
inline CityPlotInfo::CityPlotInfo()
    : Resource(GameCore::ResourceTypes::NO_RESOURCE),
      Feature(GameCore::FeatureTypes::NO_FEATURE),
      Location(),
      Neighbors{},
      DistrictPresentValue(nullptr),
      BuildingAdjacencyBonuses(nullptr),
      ImprovementPresentValue(nullptr),
      ProjectPresentValue(nullptr),
      UnitPresentValue(nullptr),
      Reservation(nullptr),
      HasImprovement(false),
      HasPillagedImprovement(false),
      FeatureRemovable(false),
      CanBuildImprovement(false),
      CanBuildDistrict(false),
      CanPlaceBuilding(false),
      CanPurchase(false),
      NeighborCanHaveDistrict(false),
      Revealed(false),
      Owned(false),
      Worked(false) {}
}
