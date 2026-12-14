#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/plot.hpp"

namespace c6::requirements {

class PlotAnyAdjacentResource : public AdjacentPlotRequirement {
public:
    // Linux XP2 RVA 0x25d4b50
    explicit PlotAnyAdjacentResource(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    // Linux XP2 RVA 0x23c5670
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE"; }
    bool AdjacentPlotRequirement_OnInitialize(const Parameters&) override;
    State TestAdjacentPlot(const Plot* center, const Plot* neighbor) override;
    void OnResourceChanged(const Plot* plot);
    void OnResourceChangedConst(const Plot* plot);
private:
    PlotSubscriptions events_{};

public:
    // XP2 declaration 0x23c5680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c5ab0
    // XP2 declaration 0x23c5b60
    void Destruct();
};

} // namespace c6::requirements
