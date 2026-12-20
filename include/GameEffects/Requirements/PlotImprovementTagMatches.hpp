#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace GameEffects::Requirements {

class PlotImprovementTagMatches : public Simulation::Requirements::PlotLeaf {
public:
    explicit PlotImprovementTagMatches(Simulation::Requirements::PlotConditions& data);
    ~PlotImprovementTagMatches() override;
    // Linux XP2 RVA 0x238d9e0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES"; }
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
private:
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    std::string m_Tag{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
