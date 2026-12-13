#pragma once

#include "c6/plot_requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentTerrainTypeMatches
namespace GameEffects::Requirements {
class PlotAdjacentTerrainTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x23c4e90
    // XP2 declaration 0x23c4ef0
    virtual ~PlotAdjacentTerrainTypeMatches();  // virtual slot 0
    // XP2 declaration 0x23c4c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::TerrainTypes m_eTerrainType;  // offset 0xa4
    GameCore::Message::Handle m_PlotAnnexedHandle;  // offset 0xa8
};
}
#endif // XP2 scaffold
