#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace Data { class TypedVariant; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::WorldBuilder { class ValueChangeHandler; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Map/Properties/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/RouteTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/WorldBuilder/ChangedObjects.hpp"
#include "GameCore/WorldBuilder/Command/IResultCode.hpp"
#include "GameCore/WorldBuilder/Map/PlotIndicies.hpp"
#include "GameCore/WorldBuilder/Map/PlotValueHandler.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class Manager {
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::Map::Manager::ValueHandlerMap m_kValueHandlers;
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;
public:
    // XP2 declaration 0x2d5fee0
    Manager() = default;
    // XP2 declaration 0x2d5ff10
    ~Manager() = default;
    // XP2 declaration 0x2d5ff30
    void Initialize();
    // XP2 declaration 0x2d600a0
    void Uninitialize();
    // XP2 declaration 0x2d600b0
    bool SetTerrain(GameCore::TerrainTypes eTerrainType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60610
    bool SetContinent(GameCore::ContinentTypes eContinentType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d606f0
    bool SetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eFeatureDirection, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60830
    bool SetResource(GameCore::ResourceTypes eResourceType, int iAmount, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60740
    bool SetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60880
    bool SetRoute(GameCore::RouteTypes eRouteType, bool bPillaged, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60320
    GameCore::WorldBuilder::Command::IResultCode EditRiver(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation);
    // XP2 declaration 0x2d60920
    bool DoesPlotBorderRiver(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d604a0
    bool EditCliff(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation);
    // XP2 declaration 0x2d60a60
    bool SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d60ae0
    bool SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::WorldBuilder::Map::PlotIndicies & kPlots);
    // XP2 declaration 0x2d60c00
    bool SetAllRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d60d20
    void SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, ::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d60da0
    void SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d60e40
    const GameCore::WorldBuilder::ValueEntry & GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType);
    // XP2 declaration 0x2d60ea0
    const GameCore::WorldBuilder::ValueEntry & GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName);
    // XP2 declaration 0x2d60d10
    static GameCore::WorldBuilder::Map::Manager & GetInstance();
    // XP2 declaration 0x2d66f60
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5ed20
    static void OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType);
private:
    Manager(const GameCore::WorldBuilder::Map::Manager &);
    GameCore::WorldBuilder::Map::Manager & operator=(const GameCore::WorldBuilder::Map::Manager &);
    // XP2 declaration 0x2d60e00
    GameCore::WorldBuilder::Map::PlotValueHandler * FindValueHandler(uint uiType);
    // XP2 declaration 0x2d60020
    void RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Map::PlotValueHandler * pkHandler);
    // XP2 declaration 0x2d5ffc0
    void ClearValueHandlers();
};

} // namespace GameCore::WorldBuilder::Map
