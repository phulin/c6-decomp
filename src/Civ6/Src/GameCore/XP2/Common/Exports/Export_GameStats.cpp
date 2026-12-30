#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88d20
void GameStats::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88d80
float GameStats::GetAverageEmergencyAllianceSize() const {
    return m_Stats.GetAverageEmergencyAllianceSize();
}

// Linux XP2 RVA 0x2c88d70
int GameStats::GetLargestEmergencyAllianceSize() const {
    return m_Stats.GetLargestEmergencyAllianceSize();
}

// Linux XP2 RVA 0x2c88d60
int GameStats::GetSmallestEmergencyAllianceSize() const {
    return m_Stats.GetSmallestEmergencyAllianceSize();
}

// Linux XP2 RVA 0x2c88d30
int GameStats::GetTotalAlliancesFormed() const {
    return m_Stats.GetTotalAlliancesFormed();
}

// Linux XP2 RVA 0x2c88d40
int GameStats::GetTotalEmergencyAlliances() const {
    return m_Stats.GetTotalEmergencyAlliances();
}

// Linux XP2 RVA 0x2c88d50
int GameStats::GetTotalFreeCities() const {
    return m_Stats.GetTotalFreeCities();
}

// Linux XP2 RVA 0x2c88cc0
void * GameStats::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameStats1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c88c90
GameStats::GameStats(const GameCore::Game::Stats & stats) : m_Stats(stats), m_uiRefCount(1) {}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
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

void GameStats::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c88c80
void* GameStats::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
