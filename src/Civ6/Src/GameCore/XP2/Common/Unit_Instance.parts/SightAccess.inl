#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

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
