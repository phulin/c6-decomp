#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e1c00
inline int SightModifiers::GetSightRange() const {
    return m_iSightRange;
}

} // namespace GameCore::Unit
