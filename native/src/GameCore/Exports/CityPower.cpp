#include "GameCore/Exports/CityPower.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c190
CityPower::CityPower(GameCore::City::Power * pkPower)
    : m_pkPower(pkPower), m_pkCachePower(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c1d0
CityPower::CityPower(const GameCore::Cache::City::Power * pkPower)
    : m_pkPower(nullptr), m_pkCachePower(pkPower), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7c280
void CityPower::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7c3b0
unsigned int CityPower::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7c3c0
unsigned int CityPower::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
