#include "GameCore/Exports/CityReligion.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c400
CityReligion::CityReligion(GameCore::City::Religion * pkInstance)
    : m_pkInstance(pkInstance), m_pkCacheInstance(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c440
CityReligion::CityReligion(const GameCore::Cache::City::Religion * pkInstance)
    : m_pkInstance(nullptr), m_pkCacheInstance(pkInstance), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c4f0
void CityReligion::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7c650
unsigned int CityReligion::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7c660
unsigned int CityReligion::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
