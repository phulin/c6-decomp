#pragma once

#include "c6/plot_requirements.hpp"

namespace c6::requirements {

class PlotNearCapital : public PlotLeaf {
public:
    // Linux XP2 RVA 0x2548ae0
    explicit PlotNearCapital(PlotConditions& data) : PlotLeaf(data) {}
    // Linux XP2 RVA 0x238e880
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_NEAR_CAPITAL"; }
private:
    std::int32_t m_iMinDistance{};
    std::int32_t m_iMaxDistance{};
    Unsubscribe m_PlayerCapitalChanged{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotNearCapital
namespace GameEffects::Requirements {
class PlotNearCapital : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e930
    // XP2 declaration 0x238e990
    virtual ~PlotNearCapital();  // virtual slot 0
    // XP2 declaration 0x238e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238e9b0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 24
    // XP2 declaration 0x238eb90
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);  // virtual slot 25
    // XP2 declaration 0x238ec40
    void OnCapitalCityChanged(const GameCore::City::Instance * city);
    int m_iMinDistance;  // offset 0xa0
    int m_iMaxDistance;  // offset 0xa4
    GameCore::Message::Handle m_PlayerCapitalChanged;  // offset 0xa8
};
}
#endif // XP2 scaffold
