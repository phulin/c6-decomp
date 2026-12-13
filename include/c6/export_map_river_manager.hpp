#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapRiverManager
namespace GameCore::Exports {
class MapRiverManager : public GameCore::Interfaces::IMapRiverManager1 {
public:
    // XP2 declaration 0x2c8b800
    MapRiverManager(const GameCore::Map::River::Manager * pkMapRiverManager);
    // XP2 declaration 0x2c8b840
    MapRiverManager(const GameCore::Cache::Map::River::Manager * pkMapRiverManager);
    // XP2 declaration 0x2c8b880
    ~MapRiverManager();
    // XP2 declaration 0x2c8b890
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8b900
    virtual uint GetNumRivers() const;  // virtual slot 2
    // XP2 declaration 0x2c8b940
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint uiIndex) const;  // virtual slot 3
    // XP2 declaration 0x2c8b990
    virtual GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;  // virtual slot 4
    // XP2 declaration 0x2c8b9f0
    virtual Localization::String GetRiverNameString(int iPlotIndex) const;  // virtual slot 5
    // XP2 declaration 0x2c8ba50
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;  // virtual slot 6
    // XP2 declaration 0x2c8bab0
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;  // virtual slot 7
    // XP2 declaration 0x2c8bb10
    virtual int GetNumFloodableRivers() const;  // virtual slot 8
    // XP2 declaration 0x2c8bb50
    virtual int GetNumFloods() const;  // virtual slot 9
    // XP2 declaration 0x2c8bb90
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;  // virtual slot 10
    // XP2 declaration 0x2c8bbe0
    virtual bool CanBeFlooded(int iPlotIndex) const;  // virtual slot 11
    // XP2 declaration 0x2c8bc30
    virtual bool IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const;  // virtual slot 12
protected:
    const GameCore::Map::River::Manager * m_pkMapRiverManager;  // offset 0x8
    const GameCore::Cache::Map::River::Manager * m_pkCacheMapRiverManager;  // offset 0x10
    // XP2 declaration 0x2c8b8f0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8bcb0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8bcc0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8b7e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b7f0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
