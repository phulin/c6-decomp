#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88280
int GameEras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.GetPlayerCurrentScore(ePlayer);
}

// Linux XP2 RVA 0x2c882a0
bool GameEras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.HasDarkAge(ePlayer);
}

// Linux XP2 RVA 0x2c88290
bool GameEras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.HasGoldenAge(ePlayer);
}

// Linux XP2 RVA 0x2c88270
void GameEras::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88210
void * GameEras::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameEras1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c881e0
GameEras::GameEras(const GameCore::Game::Eras & eras) : m_Eras(eras) {
    m_uiRefCount = 1;
#ifndef _MSC_VER
    const_cast<GameCore::Game::Eras &>(m_Eras) = eras;
#endif
}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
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

void GameEras::operator delete(void* p) { Context::Free(p); }

// Linux XP2 RVA 0x2c881d0
void* GameEras::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
