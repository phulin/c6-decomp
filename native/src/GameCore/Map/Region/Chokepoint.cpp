#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "GameCore/PlotCoord.hpp"
#include "Types/Vector.inl"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02970
void Chokepoint::Reset() { Uninitialize(); }

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02b70
Chokepoint::Chokepoint() : m_initialized(false), m_id(~0u) {}

// Linux XP2 RVA 0x2d02bd0
Chokepoint::~Chokepoint() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d02ec0
void Region::Chokepoint::SetID(GameCore::IDType iID) {
    m_id = iID;
}

// Linux XP2 RVA 0x2d063d0
GameCore::IDType Region::Chokepoint::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2d06460
uint Region::Chokepoint::NumRegions() const {
    return m_joinedAreas.size();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d071d0
const GameCore::PlotCoord & Region::Chokepoint::GetStart() const {
    return m_endPoints[0];
}

// Linux XP2 RVA 0x2d071e0
const GameCore::PlotCoord & Region::Chokepoint::GetEnd() const {
    return m_endPoints[1];
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02e90
void Chokepoint::Uninitialize() {
    m_initialized = false;
    m_id = ~0u;
    m_endPoints.clear();
    m_joinedAreas.clear();
    m_chokepoints.clear();
}

} // namespace GameCore::Map::Region
