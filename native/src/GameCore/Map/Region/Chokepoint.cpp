#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02970
void Chokepoint::Reset() { Uninitialize(); }

} // namespace GameCore::Map::Region
