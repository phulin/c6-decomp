#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x208ea10
inline const GameCore::Player::IDList & Manager::GetAliveMinorIDs() const { return m_aAliveMinorCivIDs; }

} // namespace GameCore::Player
