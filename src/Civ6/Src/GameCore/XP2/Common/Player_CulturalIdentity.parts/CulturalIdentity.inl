#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2879300
inline bool CulturalIdentity::GetSkipFreeCityStep() const {
    return m_iGetSkipFreeCityStep.get() > 0;
}

} // namespace GameCore::Player
