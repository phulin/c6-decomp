#pragma once
#include "GameCore/Cache/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
namespace GameCore::Cache::Game {
inline void DiplomaticRelations::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void DiplomaticRelations::Check(const GameCore::Game::DiplomaticRelations* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
