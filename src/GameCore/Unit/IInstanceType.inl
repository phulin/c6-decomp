#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x1fe4ef0
inline UnitTypes IInstance::GetType() const {
    return m_eTypeIndex.get();
}

} // namespace GameCore::Unit
