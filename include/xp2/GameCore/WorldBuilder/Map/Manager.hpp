#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

class Manager {
public:
    // XP2 declaration 0x2d5ed20
    static void OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType);
    // XP2 declaration 0x2d5fee0
    Manager();
    // XP2 declaration 0x2d5ff10
    ~Manager();
    // XP2 declaration 0x2d5ff30
    void Initialize();
private:
    // XP2 declaration 0x2d5ffc0
    void ClearValueHandlers();
    // XP2 declaration 0x2d60020
    void RegisterValueHandler(unsigned int uiType, GameCore::WorldBuilder::Map::PlotValueHandler * pkHandler);
public:
    // XP2 declaration 0x2d600a0
    void Uninitialize();
    // XP2 declaration 0x2d600b0
    bool SetTerrain(GameCore::TerrainTypes eTerrainType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60320
    GameCore::WorldBuilder::Command::IResultCode EditRiver(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation);
    // XP2 declaration 0x2d604a0
    bool EditCliff(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation);
    // XP2 declaration 0x2d60610
    bool SetContinent(GameCore::ContinentTypes eContinentType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d606f0
    bool SetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eFeatureDirection, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60740
    bool SetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60830
    bool SetResource(GameCore::ResourceTypes eResourceType, int iAmount, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60880
    bool SetRoute(GameCore::RouteTypes eRouteType, bool bPillaged, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60920
    bool DoesPlotBorderRiver(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60a60
    bool SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60ae0
    bool SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::WorldBuilder::Map::PlotIndicies & kPlots);
    // XP2 declaration 0x2d60c00
    bool SetAllRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d60d10
    static GameCore::WorldBuilder::Map::Manager & GetInstance();
    // XP2 declaration 0x2d60d20
    // DWARF: void SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, Data::TypedVariant && kValue);
    void SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, xp2::Type<"Data::TypedVariant"> && kValue);
    // XP2 declaration 0x2d60da0
    void SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, GameCore::WorldBuilder::ValueEntry && kValue);
private:
    // XP2 declaration 0x2d60e00
    GameCore::WorldBuilder::Map::PlotValueHandler * FindValueHandler(unsigned int uiType);
public:
    // XP2 declaration 0x2d60e40
    const GameCore::WorldBuilder::ValueEntry & GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType);
    // XP2 declaration 0x2d60ea0
    const GameCore::WorldBuilder::ValueEntry & GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName);
    // XP2 declaration 0x2d66f60
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
private:
    xp2::Type<"GameCore::WorldBuilder::Map::Manager::ValueHandlerMap"> m_kValueHandlers;  // 0x0
    xp2::Type<"GameCore::WorldBuilder::ChangedObjects"> m_kChangedObjects;  // 0x48
};

} // namespace xp2::GameCore::WorldBuilder::Map
