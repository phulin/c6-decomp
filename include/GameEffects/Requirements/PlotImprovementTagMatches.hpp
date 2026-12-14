#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238dc30
// Linux XP2 RVA 0x238dcc0
class PlotImprovementTagMatches : public Simulation::Requirements::PlotLeaf {
public:
    // Linux XP2 RVA 0x2544070
    explicit PlotImprovementTagMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    // Linux XP2 RVA 0x238d9e0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES"; }
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
private:
    Simulation::Requirements::PlotSubscriptions events_{};
    std::string m_Tag{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
