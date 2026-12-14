#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Plot.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2390b10
// Linux XP2 RVA 0x2390bc0
class PlotWonderEra : public PlotLeaf {
public:
    // Linux XP2 RVA 0x254de30
    explicit PlotWonderEra(PlotConditions& data) : PlotLeaf(data) {}
    // Linux XP2 RVA 0x2390830
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_WONDER_IS_ERA"; }
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot*) override;
    void OnBuildingConstructed(Int owner, Int building);
    void OnBuildingDestroyed(Int owner, Int building);
    void OnBuildingPillageChanged(Int owner, Int building);
private:
    std::int32_t m_EraAtLeastIndex{};
    std::int32_t m_EraAtMostIndex{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
