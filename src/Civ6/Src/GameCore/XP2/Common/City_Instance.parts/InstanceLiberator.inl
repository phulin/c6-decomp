#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2713030
inline GameCore::PlayerTypes Instance::GetLiberator() const {
    return m_eLiberator.get();
}

} // namespace GameCore::City
