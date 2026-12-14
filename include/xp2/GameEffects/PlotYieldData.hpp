#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class PlotYieldData {
public:
    // XP2 declaration 0x23f1c80
    PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x23f1ca0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x243d770
    ~PlotYieldData();
private:
    const GameCore::City::Instance * m_pCity;  // 0x0
    const GameCore::Map::Plot::Instance * m_pPlot;  // 0x8
    xp2::Type<"const GameCore::ImprovementTypes"> m_eImprovementOverride;  // 0x10
    xp2::Type<"std::__1::vector<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > >"> m_PlotYields;  // 0x18
};

} // namespace xp2::GameEffects
