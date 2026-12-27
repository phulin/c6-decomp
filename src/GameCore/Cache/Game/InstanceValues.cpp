#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Reflection/Constants1.hpp"
#include "GameCore/Game/Reflection/Variants1.hpp"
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
