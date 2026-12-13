#pragma once

#include "c6/plot_requirements.hpp"

namespace c6::requirements {

class PlotAnyAdjacentResource : public AdjacentPlotRequirement {
public:
    // Linux XP2 RVA 0x25d4b50
    explicit PlotAnyAdjacentResource(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    // Linux XP2 RVA 0x23c5670
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE"; }
    bool AdjacentPlotRequirement_OnInitialize(const Parameters&) override;
    State TestAdjacentPlot(const Plot* center, const Plot* neighbor) override;
    void OnResourceChanged(const Plot* plot);
    void OnResourceChangedConst(const Plot* plot);
private:
    PlotSubscriptions events_{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAnyAdjacentResource
namespace GameEffects::Requirements {
class PlotAnyAdjacentResource : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x23c5ab0
    // XP2 declaration 0x23c5b60
    virtual ~PlotAnyAdjacentResource();  // virtual slot 0
    // XP2 declaration 0x23c5680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::Message::Handle m_PlotAnnexedHandle;  // offset 0xa8
    GameCore::Message::Handle m_ResourceHarvestedHandle;  // offset 0xb8
    GameCore::Message::Handle m_PlayerResourcesPlotVisibilityChangedHandle;  // offset 0xc8
};
}
#endif // XP2 scaffold
