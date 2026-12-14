#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IMapTerrainManager1.hpp"

namespace GameCore::Exports {

class MapTerrainManager : public GameCore::Interfaces::IMapTerrainManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager);
    MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager);
    ~MapTerrainManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8be40
    GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const override;
    // XP2 declaration 0x2c8be80
    bool IsFlooded(int iPlotIndex) const override;
    // XP2 declaration 0x2c8beb0
    bool IsSubmerged(int iPlotIndex) const override;
    // XP2 declaration 0x2c8bee0
    bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const override;
    // XP2 declaration 0x2c8bf10
    bool GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const override;
    // XP2 declaration 0x2c8bf30
    // DWARF: virtual void GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;
    void GetProtectedPlots(xp2::Type<"GameCore::Interfaces::IMapTerrainManager1::PlotArray"> & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Map::Terrain::Manager * m_pkMapTerrainManager;  // 0x8
    const GameCore::Cache::Map::Terrain::Manager * m_pkCacheMapTerrainManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
