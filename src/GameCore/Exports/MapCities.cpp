#include "GameCore/Player/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/MapCities.hpp"
#include "GameCore/Cache/Map/CityContainer.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "au/GameCore/Exports/MapCities.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a8f0
void MapCities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8a900
void * MapCities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8a9a0
void * MapCities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapCities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapCities1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
MapCities::~MapCities() = default;
}

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8aa10
const GameCore::Player::ComponentID MapCities::GetCity(int iX, int iY) const {
    return (m_pkMapCities ? m_pkMapCities : m_pkCacheMapCities)->GetCity(iX, iY);
}

// Linux XP2 RVA 0x2c8aa40
const GameCore::Player::ComponentID MapCities::GetDistrict(int iX, int iY) const {
    return (m_pkMapCities ? m_pkMapCities : m_pkCacheMapCities)->GetDistrict(iX, iY);
}

} // namespace GameCore::Exports
