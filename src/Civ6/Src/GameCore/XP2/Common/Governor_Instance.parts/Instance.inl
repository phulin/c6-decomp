#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

namespace GameCore::Governor {

// Linux XP2 RVA 0x211e0d0
inline const GameCore::GovernorTypes Instance::GetType() const {
    return m_eGovernorType;
}

} // namespace GameCore::Governor
