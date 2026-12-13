#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapTerrainManager1
namespace GameCore::Interfaces {
class IMapTerrainManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8bfa0
    IMapTerrainManager1();
private:
    using PlotArray = eastl::vector<int, eastl::allocator>;
public:
    // XP2 declaration 0x2c8a7f0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::CoastalLowlandTypes GetCoastalLowlandType(int) const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsFlooded(int) const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsSubmerged(int) const = 0;  // virtual slot 4
    // No separate body
    virtual bool GetCoastalLowlandInfo(int, GameCore::Map::Reflection::CoastalLowLand1 *) const = 0;  // virtual slot 5
    // No separate body
    virtual bool GetCoastalLowlandInfo(int, GameCore::Map::Reflection::CoastalLowLandProtection1 *) const = 0;  // virtual slot 6
    // No separate body
    virtual void GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray &, const GameCore::Player::CityID &, GameCore::CoastalLowlandTypes) const = 0;  // virtual slot 7
};
}
#endif // XP2 scaffold
