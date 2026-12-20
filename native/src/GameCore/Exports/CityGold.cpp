#include "GameCore/Exports/CityGold.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/CityGold/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ba30
CityGold::CityGold(GameCore::City::Gold * pkGold)
    : m_pkGold(pkGold), m_pkCacheGold(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ba70
CityGold::CityGold(const GameCore::Cache::City::Gold * pkGold)
    : m_pkGold(nullptr), m_pkCacheGold(pkGold), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7bb20
void CityGold::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7bc80
unsigned int CityGold::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c7bc90
unsigned int CityGold::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
