#include "GameCore/Exports/MapCities.hpp"
#include "GameCore/Cache/Map/CityContainer.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a910
MapCities::MapCities(const GameCore::Map::CityContainer * pkMapCities)
    : m_pkMapCities(pkMapCities), m_pkCacheMapCities(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8a950
MapCities::MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities)
    : m_pkMapCities(nullptr), m_pkCacheMapCities(pkMapCities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8aa00
void MapCities::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8aab0
unsigned int MapCities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8aac0
unsigned int MapCities::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
