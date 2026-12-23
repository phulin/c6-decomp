#include "GameCore/AI/CityPlotInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd5890
CityPlotInfo::CityPlotInfo()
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

} // namespace GameCore::AI
