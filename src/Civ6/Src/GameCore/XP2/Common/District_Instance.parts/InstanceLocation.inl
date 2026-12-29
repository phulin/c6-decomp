#pragma once

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

// Linux XP2 RVA 0x2002c90
inline const GameCore::PlotCoord & GameCore::District::Instance::GetLocation() const { return m_kLocation.get(); }
