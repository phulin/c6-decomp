#pragma once

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::City {
inline bool CInstance::IsDelayedDeath() const {
    return m_bDelayedDeath.get();
}
}
