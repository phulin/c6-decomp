#pragma once

#include "GameCore/Diplomacy/Deal/Instance.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x206f800
inline void Instance::SetIsDemand(bool demand) { m_bIsDemand = demand; }

// Linux XP2 RVA 0x206f7d0
inline bool Instance::IsDemand() const { return m_bIsDemand; }

// Linux XP2 RVA 0x206f810
inline void Instance::SetIsGift(bool gift) { m_bIsGift = gift; }

// Linux XP2 RVA 0x206f820
inline bool Instance::IsGift() const { return m_bIsGift; }

} // namespace GameCore::Diplomacy::Deal
