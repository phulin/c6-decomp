#pragma once

#include "GameCore/Diplomacy/Deal/Instance.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x206f470
inline PlayerTypes Instance::GetPlayer1() const { return m_ePlayer1; }

// Linux XP2 RVA 0x206f480
inline PlayerTypes Instance::GetPlayer2() const { return m_ePlayer2; }

} // namespace GameCore::Diplomacy::Deal
