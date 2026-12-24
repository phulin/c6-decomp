#pragma once

#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Combat/Member.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28e0820
inline const Player::ComponentID& Member::GetID() const { return m_ID; }

// Linux XP2 RVA 0x28e0440
inline bool Member::GetFlag(Member::MemberFlags eFlag) const {
    return static_cast<unsigned>(eFlag) < static_cast<unsigned>(MAX_FLAGS) &&
           (m_bfFlags & (1u << eFlag));
}

// Linux XP2 RVA 0x2100a00
inline PlayerTypes Member::GetPlayer() const { return m_ID.GetOwner(); }

// Linux XP2 RVA 0x2429c70
inline int Member::GetMaxHitPoints() const { return m_iMaxHitPoints; }

// Linux XP2 RVA 0x2429c80
inline int Member::GetFinalDamageTo() const { return m_iFinalDamageTo; }

// Linux XP2 RVA 0x28e05d0
inline void Member::SetDamageTo(int iDamage) { m_iDamageTo = static_cast<int16>(iDamage); }

// Linux XP2 RVA 0x28e05e0
inline void Member::SetFinalDamageTo(int iFinalDamage) { m_iFinalDamageTo = static_cast<int16>(iFinalDamage); }

// Linux XP2 RVA 0x28e05f0
inline void Member::SetDamageFrom(int iDamageFrom) { m_iDamageFrom = static_cast<int16>(iDamageFrom); }

} // namespace GameCore::Combat
