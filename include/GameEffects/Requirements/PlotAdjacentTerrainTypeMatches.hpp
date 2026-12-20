#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentTerrainTypeMatches : public AdjacentPlotRequirement {
public:
    explicit PlotAdjacentTerrainTypeMatches(Simulation::Requirements::PlotConditions& data);
    ~PlotAdjacentTerrainTypeMatches() override;
    // Linux XP2 RVA 0x23c4c30
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES"; }
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* neighbor) override;
    void OnPlotChanged(const Plot* plot);
private:
    std::int32_t m_eTerrainType{};
    GameCore::Message::Handle m_PlotAnnexedHandle;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
