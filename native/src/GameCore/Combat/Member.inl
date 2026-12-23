#pragma once

#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Combat/Member.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x2100a00
inline PlayerTypes Member::GetPlayer() const { return m_ID.GetOwner(); }

// Linux XP2 RVA 0x2429c70
inline int Member::GetMaxHitPoints() const { return m_iMaxHitPoints; }

// Linux XP2 RVA 0x2429c80
inline int Member::GetFinalDamageTo() const { return m_iFinalDamageTo; }

} // namespace GameCore::Combat
