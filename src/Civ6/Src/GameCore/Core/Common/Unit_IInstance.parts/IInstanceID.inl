#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2021490
inline uint IInstance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::Unit
