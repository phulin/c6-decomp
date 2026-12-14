#pragma once

#include "c6/plot_requirements.hpp"

namespace c6::requirements {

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotWonderEra
namespace GameEffects::Requirements {
class PlotWonderEra : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x2390b10
    // XP2 declaration 0x2390bc0
    virtual ~PlotWonderEra();  // virtual slot 0
    // XP2 declaration 0x2390840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    GameCore::Message::Handle m_OnBuildingConstructedHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;  // offset 0xb0
    GameCore::Message::Handle m_OnBuildingPillagedHandle;  // offset 0xc0
    GameCore::EraTypes m_EraAtLeastIndex;  // offset 0xd0
    GameCore::EraTypes m_EraAtMostIndex;  // offset 0xd4
};
}
#endif // XP2 scaffold
