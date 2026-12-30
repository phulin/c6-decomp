#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_QuestsManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_QuestsManager_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IQuestsManager.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92a10
QuestsManager::QuestsManager(GameCore::Quests::Manager * pkQuestsManager)
    : m_pkQuestsManager(pkQuestsManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92ab0
void QuestsManager::Destroy() {
    DecrementReference();
}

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

// Linux XP2 RVA 0x2c92ac0
bool QuestsManager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) {
    return m_pkQuestsManager->HasActiveQuestFromPlayer(eActor, eFromPlayer, eQuest);
}

// Linux XP2 RVA 0x2c92ad0
void QuestsManager::FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData) {

}

// Linux XP2 RVA 0x2c92ae0
void QuestsManager::FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged) {

}

} // namespace GameCore::Exports

namespace GameCore::Exports {

QuestsManager::~QuestsManager() = default;

} // namespace GameCore::Exports
