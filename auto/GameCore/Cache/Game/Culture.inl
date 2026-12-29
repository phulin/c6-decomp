#pragma once
#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Game/Culture.hpp"
namespace GameCore::Cache::Game {
inline void Culture::Check(const GameCore::Game::Culture* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
#include "auto/GameCore/Game/Culture.inl"
namespace GameCore::Cache::Game {
inline void Culture::Uninitialize() {}
}
