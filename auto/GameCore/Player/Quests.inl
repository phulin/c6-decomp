#pragma once
#include "GameCore/Player/Quests.hpp"
inline void GameCore::Player::Quests::Reset() {
}
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
inline const GameCore::Player::Instance & GameCore::Player::Quests::GetPlayer() const {
    return *m_pPlayer;
}
inline void GameCore::Player::Quests::DoTurn() {
}
