#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
namespace GameCore::Cache::Game {
inline void Techs::Check(const GameCore::Game::Techs* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
namespace GameCore::Cache::Game {
inline void Techs::Uninitialize() {}
}
