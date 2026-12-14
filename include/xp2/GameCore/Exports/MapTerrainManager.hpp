#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapTerrainManager1.hpp"

namespace xp2::GameCore::Exports {

class MapTerrainManager : public GameCore::Interfaces::IMapTerrainManager1 {
public:
    // XP2 declaration 0x2c8bd20
    static void operator delete(void * p);
    // XP2 declaration 0x2c8bd30
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8bd40
    MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager);
    // XP2 declaration 0x2c8bd80
    MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager);
    // XP2 declaration 0x2c8bdc0
    ~MapTerrainManager();
    // XP2 declaration 0x2c8bdd0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8be30
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8be40
    virtual GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const;
    // XP2 declaration 0x2c8be80
    virtual bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2c8beb0
    virtual bool IsSubmerged(int iPlotIndex) const;
    // XP2 declaration 0x2c8bee0
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
    // XP2 declaration 0x2c8bf10
    virtual bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const;
    // XP2 declaration 0x2c8bf30
    // DWARF: virtual void GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;
    virtual void GetProtectedPlots(xp2::Type<"GameCore::Interfaces::IMapTerrainManager1::PlotArray"> & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;
protected:
    // XP2 declaration 0x2c8bfc0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8bfd0
    unsigned int DecrementReference();
private:
    const GameCore::Map::Terrain::Manager * m_pkMapTerrainManager;  // 0x8
    const GameCore::Cache::Map::Terrain::Manager * m_pkCacheMapTerrainManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
