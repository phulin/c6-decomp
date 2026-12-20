#include "GameCore/Exports/MapUnits.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c050
MapUnits::MapUnits(const GameCore::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(pkMapUnits), m_pkCacheMapUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c090
MapUnits::MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits)
    : m_pkMapUnits(nullptr), m_pkCacheMapUnits(pkMapUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8c140
void MapUnits::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8c290
unsigned int MapUnits::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8c2a0
unsigned int MapUnits::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
