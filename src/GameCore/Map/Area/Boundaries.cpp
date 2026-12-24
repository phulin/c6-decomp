#include "GameCore/Map/Area/Boundaries.hpp"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cec430
Boundaries::Boundaries() noexcept
    : m_iNorthEdge(-1), m_iSouthEdge(-1), m_iEastEdge(-1), m_iWestEdge(-1) {}

} // namespace GameCore::Map::Area
