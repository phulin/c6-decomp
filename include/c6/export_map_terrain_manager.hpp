#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapTerrainManager
namespace GameCore::Exports {
class MapTerrainManager : public GameCore::Interfaces::IMapTerrainManager1 {
public:
    // XP2 declaration 0x2c8bd40
    MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager);
    // XP2 declaration 0x2c8bd80
    MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager);
    // XP2 declaration 0x2c8bdc0
    ~MapTerrainManager();
    // XP2 declaration 0x2c8bdd0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8be40
    virtual GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const;  // virtual slot 2
    // XP2 declaration 0x2c8be80
    virtual bool IsFlooded(int iPlotIndex) const;  // virtual slot 3
    // XP2 declaration 0x2c8beb0
    virtual bool IsSubmerged(int iPlotIndex) const;  // virtual slot 4
    // XP2 declaration 0x2c8bee0
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;  // virtual slot 5
    // XP2 declaration 0x2c8bf10
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const;  // virtual slot 6
    // XP2 declaration 0x2c8bf30
    virtual void GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;  // virtual slot 7
protected:
    const GameCore::Map::Terrain::Manager * m_pkMapTerrainManager;  // offset 0x8
    const GameCore::Cache::Map::Terrain::Manager * m_pkCacheMapTerrainManager;  // offset 0x10
    // XP2 declaration 0x2c8be30
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8bfc0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8bfd0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8bd20
    static void operator delete(void * p);
    // XP2 declaration 0x2c8bd30
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
