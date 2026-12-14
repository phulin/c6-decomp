#include "GameCore/AI/CityPlotInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd5890
CityPlotInfo::CityPlotInfo()
    : Resource{-1}, Feature{-1}, Location(PlotCoord::Default()), Neighbors{},
      DistrictPresentValue{}, BuildingAdjacencyBonuses{}, ImprovementPresentValue{},
      ProjectPresentValue{}, UnitPresentValue{}, Reservation{}, HasImprovement{},
      HasDistrict{}, HasPillagedImprovement{}, FeatureRemovable{}, CanBuildImprovement{},
      CanBuildDistrict{}, CanPlaceBuilding{}, CanPurchase{}, NeighborCanHaveDistrict{},
      Revealed{}, Owned{}, Worked{} {}

// Linux XP2 RVA 0x1ff8e20
CityPlotInfo::CityPlotInfo(CityPlotInfo&&) = default;

// Linux XP2 RVA 0x1ffb730
CityPlotInfo::CityPlotInfo(const CityPlotInfo&) = default;

} // namespace GameCore::AI
