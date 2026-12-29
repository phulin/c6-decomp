#pragma once

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe2720
inline uint IInstance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::City
