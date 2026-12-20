#include "GameCore/Exports/YieldManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c947e0
YieldManager::YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager)
    : m_pkYieldManager(pkYieldManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94880
void YieldManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c94b80
unsigned int YieldManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94b90
unsigned int YieldManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
