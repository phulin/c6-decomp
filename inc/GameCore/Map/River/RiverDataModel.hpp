#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Map::River { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "FAutoVariable.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Map/River/FloodInfo.hpp"
#include "GameCore/Map/River/IRiverDataModel.hpp"
#include "GameCore/Map/River/NamedRiverTypesVector.hpp"
#include "GameCore/Map/River/PlotIndexPairVectorPtr.hpp"
#include "GameCore/Map/River/PlotIndexVectorPtr.hpp"
#include "GameCore/Map/River/RiverID.hpp"
#include "GameCore/Map/River/RiverIDVector.hpp"
#include "GameCore/Map/River/RiverList.hpp"
#include "GameCore/Map/SparsePlotData.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "uint.hpp"

namespace GameCore::Map::River {

class RiverDataModel : public GameCore::Map::River::IRiverDataModel {
public:
    GameCore::Map::River::RiverList m_aRivers;
    FAutoVariable<int, GameCore::Map::River::RiverDataModel> m_NextRiverID;
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel> m_aRiverPlots;
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel> m_aRiverFloodPlains;
    // XP2 declaration 0x2de4c00
    RiverDataModel(FAutoArchive & kParentArchive);
    // XP2 declaration 0x2de4d20
    // XP2 declaration 0x2de4dd0
    virtual ~RiverDataModel();
    // XP2 declaration 0x2de4e50
    virtual uint GetNumRivers() const;
    // XP2 declaration 0x2de4e60
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de4ea0
    virtual GameCore::Map::River::RiverID GetRiverIDAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de4ee0
    virtual int GetRiverIndexByID(GameCore::Map::River::RiverID kID) const;
    // XP2 declaration 0x2de50e0
    virtual GameCore::Map::River::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x2de51a0
    virtual const GameCore::Map::River::RiverIDVector & GetRiverIDs(int iPlotIndex) const;
    // XP2 declaration 0x2de5240
    virtual GameCore::Map::River::RiverID GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2de53f0
    virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    // XP2 declaration 0x2de5700
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de5830
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de58b0
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de58f0
    virtual GameCore::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de5930
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de59f0
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de5a70
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de5ab0
    virtual int GetNumFloodableRivers() const;
    // XP2 declaration 0x2de5b00
    virtual int GetNumFloods() const;
    // XP2 declaration 0x2de56e0
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de5c40
    virtual bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2de5c50
    virtual bool IsFlooded(int iPlotIndex, GameCore::Map::River::FloodInfo * pkFloodInfo) const;
    // XP2 declaration 0x2de5c70
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2de5da0
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2de5ee0
    virtual bool AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const;
    // XP2 declaration 0x2de4df0
    void Initialize();
    // XP2 declaration 0x2de4f50
    const GameCore::Map::River::Instance * GetRiver(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de4fc0
    const GameCore::Map::River::Instance * GetRiverByIndex(uint uiIndex) const;
    // XP2 declaration 0x2de4ff0
    GameCore::Map::River::Instance * EditRiverByIndex(uint uiIndex);
    // XP2 declaration 0x2de5020
    const GameCore::Map::River::Instance * GetRiverByID(GameCore::Map::River::RiverID riverID) const;
    // XP2 declaration 0x2de5080
    GameCore::Map::River::Instance * EditRiverByID(GameCore::Map::River::RiverID riverID);
    // XP2 declaration 0x2de52d0
    const GameCore::Map::River::Instance * GetRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2de5360
    GameCore::Map::River::Instance * EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection);
    // XP2 declaration 0x2de5b50
    const GameCore::Map::River::Instance * GetRiverInstanceForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de5bb0
    int GetRiverEdgesAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2de5f90
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x2de5fe0
    GameCore::FixedPoint GetFloodPeriod(int plotIndex, int minSeverity) const;
    // XP2 declaration 0x2de6190
    bool IsRiverInGame(GameCore::NamedRiverTypes eRiver) const;
protected:
    // XP2 declaration 0x2de4d70
    void ClearRivers();
};

} // namespace GameCore::Map::River
