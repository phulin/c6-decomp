#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2003cb0
inline bool Instance::IsAlive() const { return m_bIsAlive.get(); }

} // namespace GameCore::Player
