#pragma once

#include "GameCore/City/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe5950
inline int Instance::GetTurnCityFounded() const { return m_iTurnCityFounded.get(); }

} // namespace GameCore::City
