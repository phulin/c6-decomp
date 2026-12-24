#pragma once

#include "GameCore/District/Instance.hpp"
#include "FAutoVariableAccess.inl"

// Linux XP2 RVA 0x2002c90
inline const GameCore::PlotCoord & GameCore::District::Instance::GetLocation() const { return m_kLocation.get(); }
