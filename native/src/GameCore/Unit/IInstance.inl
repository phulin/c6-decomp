#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2004670
inline PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

} // namespace GameCore::Unit
