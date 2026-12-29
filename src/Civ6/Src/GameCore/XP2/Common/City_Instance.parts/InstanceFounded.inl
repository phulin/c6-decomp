#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe5950
inline int Instance::GetTurnCityFounded() const { return m_iTurnCityFounded.get(); }

} // namespace GameCore::City
