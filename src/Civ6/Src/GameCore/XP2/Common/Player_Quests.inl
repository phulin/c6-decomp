#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
inline void GameCore::Player::Quests::Reset() {
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
inline const GameCore::Player::Instance & GameCore::Player::Quests::GetPlayer() const {
    return *m_pPlayer;
}
inline void GameCore::Player::Quests::DoTurn() {
}
