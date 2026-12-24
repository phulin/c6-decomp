#pragma once

#include "GameCore/Unit/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c48010
inline bool Instance::CanSeeThroughFeatures() const {
    return m_bCanSeeThroughFeatures.get();
}

// Linux XP2 RVA 0x2c48020
inline bool Instance::CanSeeThroughTerrain() const {
    return m_bCanSeeThroughTerrain.get();
}

} // namespace GameCore::Unit
