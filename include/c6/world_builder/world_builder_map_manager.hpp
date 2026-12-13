#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::BaseCommand
namespace GameCore::WorldBuilder::Map {
class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d62310
    virtual ~BaseCommand();  // virtual slot 0
private:
    enum Type { CHANGE_TERRAIN = 0, CHANGE_IMPROVEMENT = 1, CHANGE_FEATURE = 2, CHANGE_RESOURCE = 3, CHANGE_ROUTE = 4, CHANGE_RIVER = 5, CHANGE_CLIFF = 6, CHANGE_REVEALED = 7, };
public:
    // XP2 declaration 0x2d5eb00
    BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, int iPlotIndex);
    // XP2 declaration 0x2d5eb30
    BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d5eb60
    BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eb90
    GameCore::Map::Plot::Instance * GetPlot();
    // XP2 declaration 0x2d5ebb0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2d5ebd0
    bool IsValidPlot() const;
protected:
    GameCore::WorldBuilder::Map::BaseCommand::Type m_eCommandType;  // offset 0x8
    int m_iPlotIndex;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandEditCliff
namespace GameCore::WorldBuilder::Map {
class CommandEditCliff : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d622b0
    virtual ~CommandEditCliff();  // virtual slot 0
    // XP2 declaration 0x2d5fcf0
    CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    static const uint COMMAND_TYPE = 949842354;
    // XP2 declaration 0x2d622d0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5fd30
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5fdd0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5fde0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5fd40
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5fd50
    virtual bool Redo();  // virtual slot 7
private:
    GameCore::DirectionTypes m_eSide;  // offset 0x10
    bool m_bAdd;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandEditRiver
namespace GameCore::WorldBuilder::Map {
class CommandEditRiver : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d62280
    virtual ~CommandEditRiver();  // virtual slot 0
private:
    enum ResultCode { JOINING_RIVERS = 2055488792, NOT_NEAR_RIVER_OR_WATER = 1411502760, SPLITTING_RIVER = -1805561157, };
public:
    // XP2 declaration 0x2d5f480
    CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    static const uint COMMAND_TYPE = 699158666;
    // XP2 declaration 0x2d622a0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5f4c0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5fc50
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5fc60
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5f4d0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5f4e0
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d5f7e0
    static GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode CanAddRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide, GameCore::WorldBuilder::Map::EdgeIndices * paNeighboringEdges);
    // XP2 declaration 0x2d5fa90
    static GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode CanRemoveRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide);
private:
    // XP2 declaration 0x2d5fad0
    GameCore::FlowDirectionTypes GetFlowDirection() const;
    GameCore::DirectionTypes m_eSide;  // offset 0x10
    bool m_bAdd;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetFeature
namespace GameCore::WorldBuilder::Map {
class CommandSetFeature : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d62190
    // XP2 declaration 0x2d621c0
    virtual ~CommandSetFeature();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -383386484, };
public:
    // XP2 declaration 0x2d621e0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5edc0
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ee40
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eec0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5f060
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5f070
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5eed0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5eee0
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::FeatureTypes m_eFeatureType;  // offset 0x10
    GameCore::DirectionTypes m_eDirection;  // offset 0x14
    GameCore::Map::Terrain::PlotIndexArray m_aFeaturePlots;  // offset 0x18
    GameCore::Map::Terrain::TerrainTypesArray m_aTerrainTypes;  // offset 0x38
    GameCore::FeatureTypes m_ePrevFeatureType;  // offset 0x58
    GameCore::DirectionTypes m_ePrevFeatureDirection;  // offset 0x5c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetImprovement
namespace GameCore::WorldBuilder::Map {
class CommandSetImprovement : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d621f0
    virtual ~CommandSetImprovement();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -1527335420, };
public:
    // XP2 declaration 0x2d62210
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5f1a0
    CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f1e0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5f210
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5f220
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5f1f0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5f200
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::ImprovementTypes m_eImprovementType;  // offset 0x10
    GameCore::PlayerTypes m_eOwner;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetResource
namespace GameCore::WorldBuilder::Map {
class CommandSetResource : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d62220
    virtual ~CommandSetResource();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 783999604, };
public:
    // XP2 declaration 0x2d62240
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5f290
    CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f2d0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5f300
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5f310
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5f2e0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5f2f0
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::ResourceTypes m_eResourceType;  // offset 0x10
    int m_iAmount;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetRevealed
namespace GameCore::WorldBuilder::Map {
class CommandSetRevealed : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d622e0
    virtual ~CommandSetRevealed();  // virtual slot 0
    // XP2 declaration 0x2d5fdf0
    CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    static const uint COMMAND_TYPE = 879429372;
    // XP2 declaration 0x2d62300
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5fe30
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5fec0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5fed0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5fe40
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5fe50
    virtual bool Redo();  // virtual slot 7
private:
    GameCore::PlayerTypes m_ePlayer;  // offset 0x10
    bool m_bRevealed;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetRoute
namespace GameCore::WorldBuilder::Map {
class CommandSetRoute : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d62250
    virtual ~CommandSetRoute();  // virtual slot 0
    // XP2 declaration 0x2d5f380
    CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot);
    static const uint COMMAND_TYPE = 1116121799;
    // XP2 declaration 0x2d62270
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5f3c0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5f460
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5f470
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5f3d0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5f3e0
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::RouteTypes m_eRouteType;  // offset 0x10
    bool m_bPillaged;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetTerrain
namespace GameCore::WorldBuilder::Map {
class CommandSetTerrain : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d62160
    virtual ~CommandSetTerrain();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 1048894043, };
public:
    // XP2 declaration 0x2d62180
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5ebf0
    CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ec20
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5ec50
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5ec60
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5ec30
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5ec40
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::TerrainTypes m_eTerrainType;  // offset 0x10
    GameCore::ContinentTypes m_eContinentType;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::Manager
namespace GameCore::WorldBuilder::Map {
class Manager {
public:
    // XP2 declaration 0x2d5fee0
    Manager();
    // XP2 declaration 0x2d5ff10
    ~Manager();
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
    void SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, Data::TypedVariant && kValue);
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
    // No separate body
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5ed20
    static void OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType);
private:
    // No separate body
    Manager(const GameCore::WorldBuilder::Map::Manager &);
    // No separate body
    GameCore::WorldBuilder::Map::Manager & operator=(const GameCore::WorldBuilder::Map::Manager &);
    // XP2 declaration 0x2d60e00
    GameCore::WorldBuilder::Map::PlotValueHandler * FindValueHandler(uint uiType);
    // XP2 declaration 0x2d60020
    void RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Map::PlotValueHandler * pkHandler);
    // XP2 declaration 0x2d5ffc0
    void ClearValueHandlers();
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::Map::Manager::ValueHandlerMap m_kValueHandlers;  // offset 0x0
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;  // offset 0x48
};
}
#endif // XP2 scaffold
