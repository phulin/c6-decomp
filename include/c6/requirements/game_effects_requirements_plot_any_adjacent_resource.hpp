#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAnyAdjacentResource
namespace GameEffects::Requirements {
class PlotAnyAdjacentResource : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x25d4b50
    PlotAnyAdjacentResource();
    // XP2 declaration 0x23c5ab0
    // XP2 declaration 0x23c5b60
    virtual ~PlotAnyAdjacentResource();  // virtual slot 0
    // XP2 declaration 0x23c5670
    static const char * GetTypeName();
    // XP2 declaration 0x23c5680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c5690
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 26
    // XP2 declaration 0x23c5b80
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);  // virtual slot 27
    // XP2 declaration 0x23c5bf0
    void OnResourceChanged(GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c5c40
    void OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot);
    GameCore::Message::Handle m_PlotAnnexedHandle;  // offset 0xa8
    GameCore::Message::Handle m_ResourceHarvestedHandle;  // offset 0xb8
    GameCore::Message::Handle m_PlayerResourcesPlotVisibilityChangedHandle;  // offset 0xc8
};
}
#endif // XP2 scaffold
