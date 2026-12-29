#pragma once
#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Game/Techs.hpp"
namespace GameCore::Cache::Game {
inline void Techs::Check(const GameCore::Game::Techs* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
namespace GameCore::Cache::Game {
inline void Techs::Uninitialize() {}
}
