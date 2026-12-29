#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

namespace GameCore::Governor {

// Linux XP2 RVA 0x2429930
inline const bool Instance::IsEstablished() const {
    return m_bIsEstablished;
}

} // namespace GameCore::Governor
