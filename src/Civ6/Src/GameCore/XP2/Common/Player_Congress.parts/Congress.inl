#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2037a80
inline int Congress::GetDiplomaticFavor() const { return m_iPlayerFavor.get(); }

} // namespace GameCore::Player
