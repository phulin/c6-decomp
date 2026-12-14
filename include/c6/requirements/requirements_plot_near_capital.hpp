#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/plot.hpp"

namespace c6::requirements {

class PlotNearCapital : public PlotLeaf {
public:
    // Linux XP2 RVA 0x2548ae0
    explicit PlotNearCapital(PlotConditions& data) : PlotLeaf(data) {}
    // Linux XP2 RVA 0x238e880
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_NEAR_CAPITAL"; }
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnCapitalCityChanged(Int owner);
private:
    std::int32_t m_iMinDistance{};
    std::int32_t m_iMaxDistance{};

public:
    // XP2 declaration 0x238e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238e930
    // XP2 declaration 0x238e990
    void Destruct();
};

} // namespace c6::requirements
