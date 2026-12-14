#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e930
// Linux XP2 RVA 0x238e990
class PlotNearCapital : public Simulation::Requirements::PlotLeaf {
public:
    // Linux XP2 RVA 0x2548ae0
    explicit PlotNearCapital(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    // Linux XP2 RVA 0x238e880
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_NEAR_CAPITAL"; }
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot*) override;
    void OnCapitalCityChanged(Int owner);
private:
    std::int32_t m_iMinDistance{};
    std::int32_t m_iMaxDistance{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
