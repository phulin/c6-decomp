#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

// Linux XP2 RVA 0x20deef0
inline int GameCore::Unit::Instance::GetBuildCharges() const {
    return m_iBuildCharges.get();
}
