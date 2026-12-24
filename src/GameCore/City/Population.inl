#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"

// Linux XP2 RVA 0x1fe4bc0
inline int GameCore::City::Instance::GetPopulation() const {
    return m_iPopulation.get();
}
