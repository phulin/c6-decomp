#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x213cfe0
inline const Experience::NameString& Experience::GetVeteranName() const {
    return m_sVeteranName;
}

} // namespace GameCore::Unit
