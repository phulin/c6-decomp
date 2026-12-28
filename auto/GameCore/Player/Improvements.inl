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
namespace GameCore::Player {
inline const ImprovementPlotVec& Improvements::GetImprovementPlots() const {
    return m_aiImprovements.get();
}
}
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Instance & Improvements::GetPlayer() const { return *m_pPlayer; }
}
namespace GameCore::Player {
inline bool Improvements::OwnsImprovementAtPlot(int iPlotID) const {
    const auto& plots = m_aiImprovements.get();
    for (size_t i = 0; i < plots.size(); ++i) {
        if (plots[i] == iPlotID) return true;
    }
    return false;
}
}
