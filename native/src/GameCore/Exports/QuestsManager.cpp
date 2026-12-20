#include "GameCore/Exports/QuestsManager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/QuestsManager/Reflection/Constants1.hpp"
#include "GameCore/QuestsManager/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92a10
QuestsManager::QuestsManager(GameCore::Quests::Manager * pkQuestsManager)
    : m_pkQuestsManager(pkQuestsManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92ab0
void QuestsManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c92b30
unsigned int QuestsManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c92b40
unsigned int QuestsManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
