#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IMapCityPlots1.hpp"

namespace GameCore::Exports {

class MapCityPlots : public GameCore::Interfaces::IMapCityPlots1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots);
    MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots);
    ~MapCityPlots();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8ac00
    GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c8ac60
    GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const override;
    // XP2 declaration 0x2c8acc0
    // DWARF: virtual uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const;
    unsigned int GetPurchasedPlots(const GameCore::Player::CityID & kID, xp2::Type<"GameCore::Interfaces::IMapCityPlots1::CityPlotArray"> & kOutput) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Map::CityPlots * m_pkMapCityPlots;  // 0x8
    const GameCore::Cache::Map::CityPlots * m_pkCacheMapCityPlots;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
