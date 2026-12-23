#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2004670
inline PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

// Linux XP2 RVA 0x26b0c20
inline PlayerTypes IInstance::GetOriginalOwner() const {
    return m_eOriginalOwner.get();
}

} // namespace GameCore::Unit
