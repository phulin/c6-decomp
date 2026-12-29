#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Map {

using PlotIndicies = std::vector<int, std::allocator<int> >;

} // namespace GameCore::WorldBuilder::Map

namespace GameCore { struct PlotCoord; }

namespace GameCore::WorldBuilder::Map {

using EdgeIndices = std::vector<GameCore::PlotCoord, std::allocator<GameCore::PlotCoord> >;

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map { class CommandSetTerrain; }
namespace GameCore::WorldBuilder::Map { class CommandSetRoute; }
namespace GameCore::WorldBuilder::Map { class CommandSetRevealed; }
namespace GameCore::WorldBuilder::Map { class CommandSetResource; }
namespace GameCore::WorldBuilder::Map { class CommandSetImprovement; }
namespace GameCore::WorldBuilder::Map { class CommandEditRiver; }
namespace GameCore::WorldBuilder::Map { class CommandEditCliff; }

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"

namespace GameCore::WorldBuilder::Map {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
    friend class ::GameCore::WorldBuilder::Map::CommandSetTerrain;
    friend class ::GameCore::WorldBuilder::Map::CommandSetRoute;
    friend class ::GameCore::WorldBuilder::Map::CommandSetRevealed;
    friend class ::GameCore::WorldBuilder::Map::CommandSetResource;
    friend class ::GameCore::WorldBuilder::Map::CommandSetImprovement;
    friend class ::GameCore::WorldBuilder::Map::CommandEditRiver;
    friend class ::GameCore::WorldBuilder::Map::CommandEditCliff;
    enum Type { CHANGE_TERRAIN = 0, CHANGE_IMPROVEMENT = 1, CHANGE_FEATURE = 2, CHANGE_RESOURCE = 3, CHANGE_ROUTE = 4, CHANGE_RIVER = 5, CHANGE_CLIFF = 6, CHANGE_REVEALED = 7, };
protected:
    GameCore::WorldBuilder::Map::BaseCommand::Type m_eCommandType;
    int m_iPlotIndex;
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
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetTerrain : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1048894043, };
protected:
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::ContinentTypes m_eContinentType;
public:
    // XP2 declaration 0x2d62180
    virtual uint GetType() const;
    // XP2 declaration 0x2d5ebf0
    CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ec20
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5ec50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5ec60
    virtual bool Undo();
    // XP2 declaration 0x2d5ec30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5ec40
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

namespace GameCore::WorldBuilder::Map {

class CommandSetFeature : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-383386484), };
protected:
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::DirectionTypes m_eDirection;
    GameCore::Map::Terrain::PlotIndexArray m_aFeaturePlots;
    GameCore::Map::Terrain::TerrainTypesArray m_aTerrainTypes;
    GameCore::FeatureTypes m_ePrevFeatureType;
    GameCore::DirectionTypes m_ePrevFeatureDirection;
public:
    // XP2 declaration 0x2d621e0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5edc0
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ee40
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eec0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f060
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f070
    virtual bool Undo();
    // XP2 declaration 0x2d5eed0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5eee0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::WorldBuilder::Map {

class CommandSetImprovement : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-1527335420), };
protected:
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::PlayerTypes m_eOwner;
public:
    // XP2 declaration 0x2d62210
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f1a0
    CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f1e0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f210
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f220
    virtual bool Undo();
    // XP2 declaration 0x2d5f1f0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f200
    virtual bool Redo();
};

// Linux XP2 RVA 0x2d5f1a0
inline CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(1), pkPlot) {
    m_eImprovementType = eImprovementType;
    m_eOwner = eOwner;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::WorldBuilder::Map {

class CommandSetResource : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 783999604, };
protected:
    GameCore::ResourceTypes m_eResourceType;
    int m_iAmount;
public:
    // XP2 declaration 0x2d62240
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f290
    CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f2d0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f300
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f310
    virtual bool Undo();
    // XP2 declaration 0x2d5f2e0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f2f0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::WorldBuilder::Map {

class CommandSetRoute : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    static const uint COMMAND_TYPE = 1116121799;
protected:
    GameCore::RouteTypes m_eRouteType;
    bool m_bPillaged;
public:
    // XP2 declaration 0x2d5f380
    CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d62270
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f3c0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f460
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f470
    virtual bool Undo();
    // XP2 declaration 0x2d5f3d0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f3e0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::WorldBuilder::Map {

class CommandEditRiver : public GameCore::WorldBuilder::Map::BaseCommand {
    enum ResultCode { JOINING_RIVERS = 2055488792, NOT_NEAR_RIVER_OR_WATER = 1411502760, SPLITTING_RIVER = -1805561157, };
public:
    static const uint COMMAND_TYPE = 699158666;
private:
    GameCore::DirectionTypes m_eSide;
    bool m_bAdd;
public:
    // XP2 declaration 0x2d5f480
    CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d622a0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f4c0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fc50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fc60
    virtual bool Undo();
    // XP2 declaration 0x2d5f4d0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f4e0
    virtual bool Redo();
    // XP2 declaration 0x2d5f7e0
    static GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode CanAddRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide, GameCore::WorldBuilder::Map::EdgeIndices * paNeighboringEdges);
    // XP2 declaration 0x2d5fa90
    static GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode CanRemoveRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide);
private:
    // XP2 declaration 0x2d5fad0
    GameCore::FlowDirectionTypes GetFlowDirection() const;
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::WorldBuilder::Map {

class CommandEditCliff : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    static const uint COMMAND_TYPE = 949842354;
private:
    GameCore::DirectionTypes m_eSide;
    bool m_bAdd;
public:
    // XP2 declaration 0x2d5fcf0
    CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d622d0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5fd30
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fdd0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fde0
    virtual bool Undo();
    // XP2 declaration 0x2d5fd40
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5fd50
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore { struct PlotCoord; }

namespace GameCore::WorldBuilder::Map {

class CommandSetRevealed : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    static const uint COMMAND_TYPE = 879429372;
private:
    GameCore::PlayerTypes m_ePlayer;
    bool m_bRevealed;
public:
    // XP2 declaration 0x2d5fdf0
    CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d62300
    virtual uint GetType() const;
    // XP2 declaration 0x2d5fe30
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fec0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fed0
    virtual bool Undo();
    // XP2 declaration 0x2d5fe40
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5fe50
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

#include "Reconstruction/inc/MSVC2012.hpp"

namespace Data { class TypedVariant; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::WorldBuilder { class ValueChangeHandler; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Values.h"

namespace GameCore::WorldBuilder::Map {

class Manager {
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::Map::Manager::ValueHandlerMap m_kValueHandlers;
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;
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

inline uint CommandSetTerrain::GetType() const {
    return 0x3e84da5b;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetFeature::GetType() const {
    return 0xe925fc8c;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetImprovement::GetType() const {
    return 0xa4f6b604;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetResource::GetType() const {
    return 0x2ebae274;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetRoute::GetType() const {
    return 0x4286aac7;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandEditRiver::GetType() const {
    return 0x29ac508a;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandEditCliff::GetType() const {
    return 0x389d71b2;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetRevealed::GetType() const {
    return 0x346b06fc;
}
}
