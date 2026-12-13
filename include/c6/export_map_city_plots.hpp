#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapCityPlots
namespace GameCore::Exports {
class MapCityPlots : public GameCore::Interfaces::IMapCityPlots1 {
public:
    // XP2 declaration 0x2c8ab00
    MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots);
    // XP2 declaration 0x2c8ab40
    MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots);
    // XP2 declaration 0x2c8ab80
    ~MapCityPlots();
    // XP2 declaration 0x2c8ab90
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8ac00
    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const;  // virtual slot 2
    // XP2 declaration 0x2c8ac60
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const;  // virtual slot 3
    // XP2 declaration 0x2c8acc0
    virtual uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const;  // virtual slot 4
protected:
    const GameCore::Map::CityPlots * m_pkMapCityPlots;  // offset 0x8
    const GameCore::Cache::Map::CityPlots * m_pkCacheMapCityPlots;  // offset 0x10
    // XP2 declaration 0x2c8abf0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8ad10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ad20
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8aae0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8aaf0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
