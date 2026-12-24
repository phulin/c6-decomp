#pragma once

#include "GameCore/Unit/Experience.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x213cfe0
inline const Experience::NameString& Experience::GetVeteranName() const {
    return m_sVeteranName;
}

} // namespace GameCore::Unit
