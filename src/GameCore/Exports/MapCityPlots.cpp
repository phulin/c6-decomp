#include "auto/GameCore/Player/CityID.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/MapCityPlots.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/MapCityPlots.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8aae0
void MapCityPlots::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8aaf0
void * MapCityPlots::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8ab90
void * MapCityPlots::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapCityPlots1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapCityPlots1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
MapCityPlots::~MapCityPlots() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8acc0
uint MapCityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const {
    if (m_pkMapCityPlots) return m_pkMapCityPlots->GetPurchasedPlots(kID, kOutput);
    if (m_pkCacheMapCityPlots) return m_pkCacheMapCityPlots->GetPurchasedPlots(kID, kOutput);
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ac60
GameCore::Player::CityID MapCityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    if (m_pkMapCityPlots) return m_pkMapCityPlots->GetPurchasedByCityID(kLocation);
    if (m_pkCacheMapCityPlots) return m_pkCacheMapCityPlots->GetPurchasedByCityID(kLocation);
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2c8ac00
GameCore::Player::CityID MapCityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    if (m_pkMapCityPlots) return m_pkMapCityPlots->GetWorkingCityID(kLocation);
    if (m_pkCacheMapCityPlots) return m_pkCacheMapCityPlots->GetWorkingCityID(kLocation);
    return GameCore::Player::CityID();
}

} // namespace GameCore::Exports
