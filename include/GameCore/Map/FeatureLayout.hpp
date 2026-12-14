#pragma once

#include <EASTL/vector.h>
#include <cstddef>
#include <cstdint>
#include "XP2/Types.hpp"

namespace GameCore::Map {

struct FeatureLayout {
    std::uint16_t m_uiLowestPlot = 0;
    FeaturePlotArray m_kPlots;

    FeatureLayout();
    ~FeatureLayout();
    [[nodiscard]] unsigned GetLowestPlotIndex() const;
    [[nodiscard]] const FeaturePlotArray& GetPlots() const;
    void Add(unsigned uiPlotIndex);
    void Clear();
};

static_assert(offsetof(FeatureLayout, m_kPlots) == 8);

} // namespace GameCore::Map
