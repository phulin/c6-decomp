#include "GameCore/Exports/CityGrowth.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/CityGrowth/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7bcd0
CityGrowth::CityGrowth(GameCore::City::Growth * pkGrowth)
    : m_pkGrowth(pkGrowth), m_pkCacheGrowth(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bd10
CityGrowth::CityGrowth(const GameCore::Cache::City::Growth * pkGrowth)
    : m_pkGrowth(nullptr), m_pkCacheGrowth(pkGrowth), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bdc0
void CityGrowth::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7be30
unsigned int CityGrowth::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7be40
unsigned int CityGrowth::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
