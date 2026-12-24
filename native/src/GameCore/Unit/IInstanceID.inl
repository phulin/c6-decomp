#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2021490
inline uint IInstance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::Unit
