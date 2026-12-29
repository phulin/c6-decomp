#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "au/GameCore/Cache/Game/Functions.cpp.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2762b70
GameCore::Cache::Game::Instance & EditInstance() { return GameCore::Cache::Context::EditGame(); }

} // namespace GameCore::Cache::Game

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_Reflection.h"
#include "au/GameCore/Cache/Game/InstanceValues.cpp.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2763380
void Instance::Fill(const GameCore::Game::Instance* pkGame, GameCore::Game::Reflection::Constants1* pkData) {
    pkData->m_eLocalPlayer = pkGame->GetLocalPlayer();
    pkData->m_iMaxTurns = pkGame->GetMaxGameTurns();
    pkData->m_iGameEndTurn = pkGame->GetGameEndTurn();
}

// Linux XP2 RVA 0x27633c0
void Instance::Fill(const GameCore::Game::Instance* pkGame, GameCore::Game::Reflection::Variants1* pkData, bool) {
    pkData->m_iCurrentTurn = pkGame->GetCurrentGameTurn();
}

} // namespace GameCore::Cache::Game
