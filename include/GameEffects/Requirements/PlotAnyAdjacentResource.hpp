#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c5ab0
// Linux XP2 RVA 0x23c5b60
class PlotAnyAdjacentResource : public AdjacentPlotRequirement {
public:
    // Linux XP2 RVA 0x25d4b50
    explicit PlotAnyAdjacentResource(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    // Linux XP2 RVA 0x23c5670
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE"; }
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot* center, const Plot* neighbor) override;
    void OnResourceChanged(const Plot* plot);
    void OnResourceChangedConst(const Plot* plot);
private:
    Simulation::Requirements::PlotSubscriptions events_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
