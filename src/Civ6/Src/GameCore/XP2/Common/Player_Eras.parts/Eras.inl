#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x24235f0
inline GameCore::EraTypes Eras::GetEra() const {
    return m_eEra.get();
}

} // namespace GameCore::Player
