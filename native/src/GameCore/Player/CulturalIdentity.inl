#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/CulturalIdentity.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2879300
inline bool CulturalIdentity::GetSkipFreeCityStep() const {
    return m_iGetSkipFreeCityStep.get() > 0;
}

} // namespace GameCore::Player
