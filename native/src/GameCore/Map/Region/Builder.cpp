#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d04570
Builder::~Builder() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d04550
Region::Builder::Builder(GameCore::Map::Instance * map) : m_isInitialized(false), m_map(map), m_regionFinder(nullptr) {}

} // namespace GameCore::Map
