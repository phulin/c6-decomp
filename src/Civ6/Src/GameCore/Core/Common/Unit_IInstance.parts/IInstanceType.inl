#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x1fe4ef0
inline UnitTypes IInstance::GetType() const {
    return m_eTypeIndex.get();
}

} // namespace GameCore::Unit
