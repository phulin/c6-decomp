#pragma once
#include "GameCore/City/CInstance.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::City {
inline bool CInstance::IsDelayedDeath() const {
    return m_bDelayedDeath.get();
}
}
