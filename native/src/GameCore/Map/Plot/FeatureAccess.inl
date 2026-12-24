#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd3d10
inline bool Plot::Instance::HasFeatureBeenAdded() const {
    return m_kVariants.m_bFeatureAdded;
}

} // namespace GameCore::Map
