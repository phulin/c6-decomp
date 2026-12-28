#include "GameCore/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/QuestsManager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/QuestsManager/Reflection/Constants1.hpp"
#include "GameCore/QuestsManager/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/QuestsManager.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92a10
QuestsManager::QuestsManager(GameCore::Quests::Manager * pkQuestsManager)
    : m_pkQuestsManager(pkQuestsManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92ab0
void QuestsManager::Destroy() {
    DecrementReference();
}





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c929f0
void QuestsManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c92a00
void * QuestsManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c92a50
void * QuestsManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IQuestsManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IQuestsManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92ac0
bool QuestsManager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) {
    return m_pkQuestsManager->HasActiveQuestFromPlayer(eActor, eFromPlayer, eQuest);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92ad0
void QuestsManager::FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData) {

}

// Linux XP2 RVA 0x2c92ae0
void QuestsManager::FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged) {

}

} // namespace GameCore::Exports
