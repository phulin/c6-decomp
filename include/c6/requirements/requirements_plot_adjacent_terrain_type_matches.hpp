#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/plot.hpp"

namespace c6::requirements {

class PlotAdjacentTerrainTypeMatches : public AdjacentPlotRequirement {
public:
    // Linux XP2 RVA 0x25d3ab0
    explicit PlotAdjacentTerrainTypeMatches(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    // Linux XP2 RVA 0x23c4c30
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES"; }
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    State TestAdjacentPlot(const Plot*, const Plot* neighbor) override;
    void OnPlotChanged(const Plot* plot);
private:
    PlotSubscriptions events_{};
    std::int32_t m_eTerrainType{};

public:
    // XP2 declaration 0x23c4c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c4e90
    // XP2 declaration 0x23c4ef0
    void Destruct();
};

} // namespace c6::requirements
