#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x238dc30
// Linux XP2 RVA 0x238dcc0
class PlotImprovementTagMatches : public PlotLeaf {
public:
    // Linux XP2 RVA 0x2544070
    explicit PlotImprovementTagMatches(PlotConditions& data) : PlotLeaf(data) {}
    // Linux XP2 RVA 0x238d9e0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES"; }
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
private:
    PlotSubscriptions events_{};
    std::string m_Tag{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
