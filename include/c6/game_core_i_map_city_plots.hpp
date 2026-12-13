#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapCityPlots1
namespace GameCore::Interfaces {
class IMapCityPlots1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8acf0
    IMapCityPlots1();
private:
    using CityPlotArray = eastl::vector<int, eastl::allocator>;
public:
    // XP2 declaration 0x2c8a830
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord &) const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord &) const = 0;  // virtual slot 3
    // No separate body
    virtual uint GetPurchasedPlots(const GameCore::Player::CityID &, GameCore::Interfaces::IMapCityPlots1::CityPlotArray &) const = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
