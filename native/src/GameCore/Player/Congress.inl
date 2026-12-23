#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Congress.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2037a80
inline int Congress::GetDiplomaticFavor() const { return m_iPlayerFavor.get(); }

} // namespace GameCore::Player
