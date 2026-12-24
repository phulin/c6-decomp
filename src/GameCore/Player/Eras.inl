#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Eras.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24235f0
inline GameCore::EraTypes Eras::GetEra() const {
    return m_eEra.get();
}

} // namespace GameCore::Player
