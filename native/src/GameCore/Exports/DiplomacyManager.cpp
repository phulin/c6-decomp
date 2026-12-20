#include "GameCore/Exports/DiplomacyManager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85560
DiplomacyManager::DiplomacyManager()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c855f0
void DiplomacyManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c85720
unsigned int DiplomacyManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85730
unsigned int DiplomacyManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
