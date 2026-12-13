#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::River::Manager
namespace GameCore::Cache::Map::River {
class Manager : public GameCore::Cache::Map::Component::IInstance {
public:
    // XP2 declaration 0x2815710
    // XP2 declaration 0x2815730
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x28150f0
    static const GameCore::Cache::Map::River::Manager & Get();
    // XP2 declaration 0x2815110
    static const GameCore::Cache::Map::River::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2815130
    static const GameCore::Cache::Map::River::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2815150
    static GameCore::Cache::Map::River::Manager & Edit();
    // XP2 declaration 0x2815170
    static GameCore::Cache::Map::River::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2815190
    static GameCore::Cache::Map::River::Manager & Edit(GameCore::Map::IInstance & kParent);
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x28151b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2815220
    static GameCore::Cache::Map::River::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    const GameCore::Cache::Map::Instance & GetParent() const;
    // No separate body
    GameCore::Cache::Map::Instance & EditParent();
private:
    using ParentType = GameCore::Map::IInstance;
public:
    // XP2 declaration 0x28152a0
    Manager(GameCore::Cache::Map::River::Manager::ParentType * pkParent);
    // XP2 declaration 0x28152d0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x28152f0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2815300
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2815310
    virtual void InitializeCache(bool bInitailizeChildObjects);  // virtual slot 11
    // XP2 declaration 0x2815320
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);  // virtual slot 12
    // XP2 declaration 0x2c8bce0
    const GameCore::Cache::Map::River::RiverDataModel & GetRiverModel() const;
protected:
    GameCore::Cache::Map::River::RiverDataModel m_kValues;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::River::RiverDataModel
namespace GameCore::Cache::Map::River {
class RiverDataModel : public GameCore::Map::River::IRiverDataModel {
public:
    // XP2 declaration 0x28156c0
    RiverDataModel();
    // XP2 declaration 0x28156f0
    virtual ~RiverDataModel();  // virtual slot 0
    // XP2 declaration 0x2815330
    virtual uint GetNumRivers() const;  // virtual slot 2
    // XP2 declaration 0x2815350
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint uiIndex) const;  // virtual slot 3
    // XP2 declaration 0x2815370
    virtual GameCore::Cache::Map::River::RiverID GetRiverIDAtIndex(uint uiIndex) const;  // virtual slot 4
    // XP2 declaration 0x2815390
    virtual int GetRiverIndexByID(GameCore::Cache::Map::River::RiverID kID) const;  // virtual slot 5
    // XP2 declaration 0x28153b0
    virtual GameCore::Cache::Map::River::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;  // virtual slot 6
    // XP2 declaration 0x28153e0
    virtual const GameCore::Cache::Map::River::RiverIDVector & GetRiverIDs(int iPlotIndex) const;  // virtual slot 7
    // XP2 declaration 0x2815400
    virtual GameCore::Cache::Map::River::RiverID GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;  // virtual slot 8
    // XP2 declaration 0x2815430
    virtual Localization::String GetRiverNameString(int iPlotIndex) const;  // virtual slot 9
    // XP2 declaration 0x2815460
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;  // virtual slot 10
    // XP2 declaration 0x2815490
    virtual GameCore::Cache::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes eRiver) const;  // virtual slot 11
    // XP2 declaration 0x28154b0
    virtual GameCore::Cache::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(uint uiIndex) const;  // virtual slot 12
    // XP2 declaration 0x28154d0
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(uint uiIndex) const;  // virtual slot 13
    // XP2 declaration 0x28154f0
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;  // virtual slot 14
    // XP2 declaration 0x2815520
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const;  // virtual slot 15
    // XP2 declaration 0x2815540
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(uint uiIndex) const;  // virtual slot 16
    // XP2 declaration 0x2815560
    virtual int GetNumFloodableRivers() const;  // virtual slot 17
    // XP2 declaration 0x2815580
    virtual int GetNumFloods() const;  // virtual slot 18
    // XP2 declaration 0x28155a0
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;  // virtual slot 19
    // XP2 declaration 0x28155c0
    virtual bool CanBeFlooded(int iPlotIndex) const;  // virtual slot 20
    // XP2 declaration 0x28155e0
    virtual bool IsFlooded(int iPlotIndex, GameCore::Cache::Map::River::FloodInfo * pkFloodInfo) const;  // virtual slot 21
    // XP2 declaration 0x2815610
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;  // virtual slot 22
    // XP2 declaration 0x2815650
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;  // virtual slot 23
    // XP2 declaration 0x2815690
    virtual bool AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const;  // virtual slot 24
};
}
#endif // XP2 scaffold
