#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "au/GameCore/Cache/Map/Functions.cpp.h"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c3b10
GameCore::Cache::Map::Instance & EditInstance() { return GameCore::Cache::Context::EditMap(); }

} // namespace GameCore::Cache::Map

#ifdef _MSC_VER
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
namespace GameCore::Cache::Map {

PlotCoord GetAdjacentPlotCoord(const PlotCoord& location, DirectionTypes direction,
                               int width, int height, bool wrapX, bool wrapY) {
    return GameCore::Map::GetAdjacentPlotCoord(location, direction, width, height, wrapX, wrapY);
}

} // namespace GameCore::Cache::Map
#endif
