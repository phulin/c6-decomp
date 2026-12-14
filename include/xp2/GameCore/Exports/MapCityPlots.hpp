#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapCityPlots1.hpp"

namespace xp2::GameCore::Exports {

class MapCityPlots : public GameCore::Interfaces::IMapCityPlots1 {
public:
    // XP2 declaration 0x2c8aae0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8aaf0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8ab00
    MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots);
    // XP2 declaration 0x2c8ab40
    MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots);
    // XP2 declaration 0x2c8ab80
    ~MapCityPlots();
    // XP2 declaration 0x2c8ab90
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8abf0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8ac00
    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8ac60
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8acc0
    // DWARF: virtual uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const;
    virtual unsigned int GetPurchasedPlots(const GameCore::Player::CityID & kID, xp2::Type<"GameCore::Interfaces::IMapCityPlots1::CityPlotArray"> & kOutput) const;
protected:
    // XP2 declaration 0x2c8ad10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ad20
    unsigned int DecrementReference();
private:
    const GameCore::Map::CityPlots * m_pkMapCityPlots;  // 0x8
    const GameCore::Cache::Map::CityPlots * m_pkCacheMapCityPlots;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
