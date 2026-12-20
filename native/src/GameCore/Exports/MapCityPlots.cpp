#include "GameCore/Exports/MapCityPlots.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ab00
MapCityPlots::MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots)
    : m_pkMapCityPlots(pkMapCityPlots), m_pkCacheMapCityPlots(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ab40
MapCityPlots::MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots)
    : m_pkMapCityPlots(nullptr), m_pkCacheMapCityPlots(pkMapCityPlots), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8abf0
void MapCityPlots::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8ad10
unsigned int MapCityPlots::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ad20
unsigned int MapCityPlots::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
