#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
namespace GameCore::Cache::Game {
inline void Culture::Check(const GameCore::Game::Culture* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
namespace GameCore::Cache::Game {
inline void Culture::Uninitialize() {}
}
