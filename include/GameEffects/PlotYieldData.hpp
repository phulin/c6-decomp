#pragma once

#include "XP2/Types.hpp"
#include <tuple>
#include <vector>

namespace GameEffects {

struct PlotYieldData {
    PlotYieldData(const GameCore::Map::Plot::Instance*, const GameCore::City::Instance*, GameCore::ImprovementTypes);
    ~PlotYieldData();
    [[nodiscard]] const GameCore::City::Instance* GetCity() const;
    [[nodiscard]] const GameCore::Map::Plot::Instance* GetPlot() const;
    [[nodiscard]] PlotIndex GetPlotIndex() const;
    [[nodiscard]] GameCore::PlotCoord GetPlotLocation() const;
    [[nodiscard]] GameCore::ImprovementTypes GetImprovementOverride() const;
    void ChangePlotYield(GameCore::YieldTypes, int amount);
    [[nodiscard]] int GetPlotYield(GameCore::YieldTypes) const;
    [[nodiscard]] std::vector<std::tuple<GameCore::YieldTypes, int>> GetPlotYields() const;

    const GameCore::City::Instance* m_pCity;
    const GameCore::Map::Plot::Instance* m_pPlot;
    const GameCore::ImprovementTypes m_eImprovementOverride;
    using YieldData = std::tuple<GameCore::YieldTypes, int>;
    std::vector<YieldData> m_PlotYields;
};

} // namespace GameEffects
