#include "GameCore/Map/Region/ContinentMarking.hpp"

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d08f50
ContinentMarking::ContinentMarking() : Centroid(PlotCoord::Default()), NumPlots(0) {}

// Linux XP2 RVA 0x2d08ff0
ContinentMarking::ContinentMarking(ContinentMarking&&) = default;

} // namespace GameCore::Map::Region
