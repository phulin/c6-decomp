#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_QuestsManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_QuestsManager_Reflection.h"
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
