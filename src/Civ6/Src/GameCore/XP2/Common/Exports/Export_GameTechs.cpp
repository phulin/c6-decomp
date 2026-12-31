#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89450
uint GameTechs::GetNumTechs() const {
    if (m_pkGameTechs) return m_pkGameTechs->GetNumTechs();
    if (m_pkCacheGameTechs) return m_pkCacheGameTechs->GetNumTechs();
    return 0;
}

// Linux XP2 RVA 0x2c89480
int GameTechs::GetTechCost(GameCore::TechTypes eTech) const {
    if (m_pkGameTechs) return m_pkGameTechs->GetTechCost(eTech, true);
    if (m_pkCacheGameTechs) return m_pkCacheGameTechs->GetTechCost(eTech);
    return 0;
}

// Linux XP2 RVA 0x2c89420
bool GameTechs::HasTech(GameCore::TechTypes eTech) const {
    if (m_pkGameTechs) return m_pkGameTechs->HasTech(eTech);
    if (m_pkCacheGameTechs) return m_pkCacheGameTechs->HasTech(eTech);
    return false;
}

// Linux XP2 RVA 0x2c89410
void GameTechs::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c893b0
void * GameTechs::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameTechs1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c89330
GameTechs::GameTechs(const GameCore::Game::Techs & kGameTechs) {
    m_uiRefCount = 1;
    m_pkGameTechs = &kGameTechs;
    m_pkCacheGameTechs = nullptr;
}

// Linux XP2 RVA 0x2c89550
int GameTechs::GetTechPrerequisites(GameCore::TechTypes eTech, GameCore::Interfaces::TechList * pkOuput) const {
    if (m_pkGameTechs) {
        const auto& prerequisites = m_pkGameTechs->GetTechPrerequisites(eTech);
        if (pkOuput) {
            pkOuput->clear();
            pkOuput->reserve(prerequisites.size());
            for (auto prerequisite : prerequisites) pkOuput->push_back(prerequisite);
        }
        return static_cast<int>(prerequisites.size());
    }
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89370
GameTechs::GameTechs(const GameCore::Cache::Game::Techs& techs)
    : m_uiRefCount(1), m_pkGameTechs(nullptr), m_pkCacheGameTechs(&techs) {}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void GameTechs::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c89320
void* GameTechs::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports

namespace GameCore::Exports {

int GameTechs::GetActiveTechs(Interfaces::TechList* output) const {
    if (m_pkGameTechs) {
        if (output) {
            output->clear();
            output->reserve(m_pkGameTechs->GetNumTechs());
            for (auto tech : *m_pkGameTechs) output->push_back(tech);
        }
        return m_pkGameTechs->GetNumTechs();
    }
    return 0;
}

} // namespace GameCore::Exports
