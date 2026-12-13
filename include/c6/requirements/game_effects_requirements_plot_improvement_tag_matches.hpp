#pragma once

#include "c6/plot_requirements.hpp"

namespace c6::requirements {

class PlotImprovementTagMatches : public PlotLeaf {
public:
    // Linux XP2 RVA 0x2544070
    explicit PlotImprovementTagMatches(PlotConditions& data) : PlotLeaf(data) {}
    // Linux XP2 RVA 0x238d9e0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES"; }
private:
    Unsubscribe m_ImprovementConstructedEventHandle{};
    Unsubscribe m_ImprovementDestroyedEventHandle{};
    std::string m_Tag{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovementTagMatches
namespace GameEffects::Requirements {
class PlotImprovementTagMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238dc30
    // XP2 declaration 0x238dcc0
    virtual ~PlotImprovementTagMatches();  // virtual slot 0
    // XP2 declaration 0x238d9f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238da00
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 24
    // XP2 declaration 0x238dce0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);  // virtual slot 25
    // XP2 declaration 0x238dd60
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;  // offset 0xa0
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;  // offset 0xb0
    std::__1::string m_Tag;  // offset 0xc0
};
}
#endif // XP2 scaffold
