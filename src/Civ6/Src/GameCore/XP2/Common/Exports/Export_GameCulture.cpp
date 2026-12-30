#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88000
int GameCulture::GetCivicCost(GameCore::CivicTypes eCivic) const {
    if (m_pkGameCulture) return m_pkGameCulture->GetCivicCost(eCivic, true);
    if (m_pkCacheGameCulture) return m_pkCacheGameCulture->GetCivicCost(eCivic);
    return 0;
}

// Linux XP2 RVA 0x2c87fd0
uint GameCulture::GetNumCivics() const {
    if (m_pkGameCulture) return m_pkGameCulture->GetNumCivics();
    if (m_pkCacheGameCulture) return m_pkCacheGameCulture->GetNumCivics();
    return 0;
}

// Linux XP2 RVA 0x2c87fa0
bool GameCulture::HasCivic(GameCore::CivicTypes eCivic) const {
    if (m_pkGameCulture) return m_pkGameCulture->HasCivic(eCivic);
    if (m_pkCacheGameCulture) return m_pkCacheGameCulture->HasCivic(eCivic);
    return false;
}

// Linux XP2 RVA 0x2c87f90
void GameCulture::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c87f30
void * GameCulture::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameCulture1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c87ef0
GameCulture::GameCulture(const GameCore::Cache::Game::Culture & kCacheGameCulture) {
    m_uiRefCount = 1;
    m_pkGameCulture = nullptr;
    m_pkCacheGameCulture = &kCacheGameCulture;
}

// Linux XP2 RVA 0x2c880d0
int GameCulture::GetCivicPrerequisites(GameCore::CivicTypes eCivic, GameCore::Interfaces::CivicList * pkOuput) const {
    if (m_pkGameCulture) {
        const auto& prerequisites = m_pkGameCulture->GetCivicPrerequisites(eCivic);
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

// Linux XP2 RVA 0x2c87eb0
GameCulture::GameCulture(const GameCore::Game::Culture& culture)
    : m_uiRefCount(1), m_pkGameCulture(&culture), m_pkCacheGameCulture(nullptr) {}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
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

void GameCulture::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c87ea0
void* GameCulture::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports

namespace GameCore::Exports {

int GameCulture::GetActiveCivics(Interfaces::CivicList* output) const {
    if (m_pkGameCulture) {
        if (output) {
            output->clear();
            output->reserve(m_pkGameCulture->GetNumCivics());
            for (auto civic : *m_pkGameCulture) output->push_back(civic);
        }
        return m_pkGameCulture->GetNumCivics();
    }
    return 0;
}

} // namespace GameCore::Exports
