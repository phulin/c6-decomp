#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

// Linux XP2 RVA 0x1fe4bc0
inline int GameCore::City::Instance::GetPopulation() const {
    return m_iPopulation.get();
}
