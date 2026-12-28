#pragma once
#include "GameCore/Cache/Game/GreatPeople.hpp"
#include "GameCore/Game/GreatPeople.hpp"
namespace GameCore::Cache::Game {
inline void GreatPeople::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void GreatPeople::Check(const GameCore::Game::GreatPeople* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
