#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/PlotIndex.hpp"

namespace GameEffects {

class PlotYieldData {
    using YieldData = std::tuple<GameCore::YieldTypes, int>;
    const GameCore::City::Instance * m_pCity;
    const GameCore::Map::Plot::Instance * m_pPlot;
    const GameCore::ImprovementTypes m_eImprovementOverride;
    std::vector<std::tuple<GameCore::YieldTypes, int>, std::allocator<std::tuple<GameCore::YieldTypes, int> > > m_PlotYields;
public:
    // XP2 declaration 0x23f1c80
    PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x243d770
    ~PlotYieldData() = default;
    PlotYieldData(const GameEffects::PlotYieldData &);
    PlotYieldData(GameEffects::PlotYieldData &&);
    GameEffects::PlotYieldData & operator=(const GameEffects::PlotYieldData &);
    GameEffects::PlotYieldData & operator=(GameEffects::PlotYieldData &&);
    // XP2 declaration 0x23f1ca0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ee2e0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2342580
    GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ee420
    GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x238e3a0
    GameCore::ImprovementTypes GetImprovementOverride() const;
    // XP2 declaration 0x23531c0
    void ChangePlotYield(GameCore::YieldTypes eYield, int amount);
    // XP2 declaration 0x23f1cb0
    int GetPlotYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x23f1ce0
    std::vector<std::tuple<GameCore::YieldTypes, int>, std::allocator<std::tuple<GameCore::YieldTypes, int> > > GetPlotYields() const;
};

} // namespace GameEffects
