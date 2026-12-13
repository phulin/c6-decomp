#pragma once

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentTerrainTypeMatches
namespace GameEffects::Requirements {
class PlotAdjacentTerrainTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x25d3ab0
    PlotAdjacentTerrainTypeMatches();
    // XP2 declaration 0x23c4e90
    // XP2 declaration 0x23c4ef0
    virtual ~PlotAdjacentTerrainTypeMatches();  // virtual slot 0
    // XP2 declaration 0x23c4c30
    static const char * GetTypeName();
    // XP2 declaration 0x23c4c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c4c50
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 26
    // XP2 declaration 0x23c4f10
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);  // virtual slot 27
    // XP2 declaration 0x23c4f30
    void OnPlotChanged(GameCore::Map::Plot::Instance * plot);
    GameCore::TerrainTypes m_eTerrainType;  // offset 0xa4
    GameCore::Message::Handle m_PlotAnnexedHandle;  // offset 0xa8
};
}
#endif // XP2 scaffold
