#pragma once

#include "c6/requirements/plot.hpp"

namespace c6::requirements {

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
};

} // namespace c6::requirements
