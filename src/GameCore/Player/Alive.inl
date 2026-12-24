#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2003cb0
inline bool Instance::IsAlive() const { return m_bIsAlive.get(); }

} // namespace GameCore::Player
