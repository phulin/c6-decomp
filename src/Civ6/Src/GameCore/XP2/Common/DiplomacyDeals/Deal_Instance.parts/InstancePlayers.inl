#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x206f470
inline PlayerTypes Instance::GetPlayer1() const { return m_ePlayer1; }

// Linux XP2 RVA 0x206f480
inline PlayerTypes Instance::GetPlayer2() const { return m_ePlayer2; }

} // namespace GameCore::Diplomacy::Deal
