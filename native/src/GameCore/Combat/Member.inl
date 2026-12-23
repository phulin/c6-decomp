#pragma once

#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Combat/Member.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x2100a00
inline PlayerTypes Member::GetPlayer() const { return m_ID.GetOwner(); }

} // namespace GameCore::Combat
