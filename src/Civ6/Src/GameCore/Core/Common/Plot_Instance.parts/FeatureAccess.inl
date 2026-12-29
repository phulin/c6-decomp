#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd3d10
inline bool Plot::Instance::HasFeatureBeenAdded() const {
    return m_kVariants.m_bFeatureAdded;
}

} // namespace GameCore::Map
