#include "GameCore/Exports/CityBuildings.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/CityBuildings/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ad10
CityBuildings::CityBuildings(GameCore::City::Buildings * pkBuildings)
    : m_pkBuildings(pkBuildings), m_pkCacheBuildings(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ad50
CityBuildings::CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings)
    : m_pkBuildings(nullptr), m_pkCacheBuildings(pkBuildings), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ae00
void CityBuildings::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b050
unsigned int CityBuildings::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7b060
unsigned int CityBuildings::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
