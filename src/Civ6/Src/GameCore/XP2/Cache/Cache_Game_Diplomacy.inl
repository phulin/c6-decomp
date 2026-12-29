#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
namespace GameCore::Cache::Game {
inline void DiplomaticRelations::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void DiplomaticRelations::Check(const GameCore::Game::DiplomaticRelations* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
