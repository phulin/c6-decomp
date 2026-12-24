#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x20deef0
inline int GameCore::Unit::Instance::GetBuildCharges() const {
    return m_iBuildCharges.get();
}
