#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe26d0
inline const Buildings & Instance::GetBuildings() const {
    return m_kBuildings.get();
}

// Linux XP2 RVA 0x2002a70
inline const Religion & Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x2002be0
inline const Resources & Instance::GetResources() const {
    return m_kResources.get();
}

} // namespace GameCore::City
