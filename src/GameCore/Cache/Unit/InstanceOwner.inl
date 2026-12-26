#pragma once

#include "GameCore/Cache/Unit/Instance.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x278a6a0
inline GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwner;
}

} // namespace GameCore::Cache::Unit
