#pragma once

#include "GameCore/Player/Manager.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x208ea10
inline const GameCore::Player::IDList & Manager::GetAliveMinorIDs() const { return m_aAliveMinorCivIDs; }

} // namespace GameCore::Player
