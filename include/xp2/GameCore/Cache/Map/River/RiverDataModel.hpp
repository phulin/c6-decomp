#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/River/IRiverDataModel.hpp"

namespace xp2::GameCore::Cache::Map::River {

class RiverDataModel : public GameCore::Map::River::IRiverDataModel {
public:
    // XP2 declaration 0x2815330
    virtual unsigned int GetNumRivers() const;
    // XP2 declaration 0x2815350
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2815370
    virtual GameCore::Cache::Map::River::RiverID GetRiverIDAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2815390
    virtual int GetRiverIndexByID(GameCore::Cache::Map::River::RiverID kID) const;
    // XP2 declaration 0x28153b0
    virtual GameCore::Cache::Map::River::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x28153e0
    virtual const GameCore::Cache::Map::River::RiverIDVector & GetRiverIDs(int iPlotIndex) const;
    // XP2 declaration 0x2815400
    virtual GameCore::Cache::Map::River::RiverID GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2815430
    // DWARF: virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    virtual xp2::Type<"Localization::String"> GetRiverNameString(int iPlotIndex) const;
    // XP2 declaration 0x2815460
    // DWARF: virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    virtual xp2::Type<"Localization::String"> GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2815490
    virtual GameCore::Cache::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x28154b0
    virtual GameCore::Cache::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x28154d0
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x28154f0
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2815520
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2815540
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2815560
    virtual int GetNumFloodableRivers() const;
    // XP2 declaration 0x2815580
    virtual int GetNumFloods() const;
    // XP2 declaration 0x28155a0
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x28155c0
    virtual bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x28155e0
    virtual bool IsFlooded(int iPlotIndex, GameCore::Cache::Map::River::FloodInfo * pkFloodInfo) const;
    // XP2 declaration 0x2815610
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2815650
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2815690
    virtual bool AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const;
    // XP2 declaration 0x28156c0
    RiverDataModel();
    // XP2 declaration 0x28156f0
    virtual ~RiverDataModel();
};

} // namespace xp2::GameCore::Cache::Map::River
