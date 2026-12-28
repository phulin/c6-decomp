#pragma once
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/City/TurnManager.hpp"
inline void GameCore::Player::TurnManager::Reset() {
}
inline void GameCore::Player::TurnManager::Uninitialize() {
}
namespace GameCore::Player {
inline TurnManager::~TurnManager() = default;
}
