#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovementTagMatches
namespace GameEffects::Requirements {
class PlotImprovementTagMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x2544070
    PlotImprovementTagMatches();
    // XP2 declaration 0x238dc30
    // XP2 declaration 0x238dcc0
    virtual ~PlotImprovementTagMatches();  // virtual slot 0
    // XP2 declaration 0x238d9e0
    static const char * GetTypeName();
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
