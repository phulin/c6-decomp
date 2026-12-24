#pragma once

#include "GameCore/Governor/Instance.hpp"

namespace GameCore::Governor {

// Linux XP2 RVA 0x2429930
inline const bool Instance::IsEstablished() const {
    return m_bIsEstablished;
}

} // namespace GameCore::Governor
