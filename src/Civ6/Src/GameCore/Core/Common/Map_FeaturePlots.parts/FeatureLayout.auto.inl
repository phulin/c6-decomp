#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
namespace GameCore::Map {
inline void FeatureLayout::Clear() { m_kPlots.clear(); }
}
namespace GameCore::Map {
inline uint FeatureLayout::GetLowestPlotIndex() const { return m_uiLowestPlot; }
}
namespace GameCore::Map {
inline const GameCore::Map::FeaturePlotArray & FeatureLayout::GetPlots() const {
    return m_kPlots;
}
}
