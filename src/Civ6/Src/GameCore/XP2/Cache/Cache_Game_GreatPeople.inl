#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
namespace GameCore::Cache::Game {
inline void GreatPeople::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void GreatPeople::Check(const GameCore::Game::GreatPeople* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
