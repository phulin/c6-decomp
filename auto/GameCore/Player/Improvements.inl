#pragma once
#include "GameCore/Player/Improvements.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Player {
inline uint Improvements::GetImprovementPlotListSize() const {
    return m_aiImprovements.get().size();
}
}
namespace GameCore::Player {
inline void Improvements::Reset() {
    m_aiImprovements.edit().clear();
    m_uiImprovementArraySize = 0u;
}
}
