#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapCities1
namespace GameCore::Interfaces {
class IMapCities1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8aa70
    IMapCities1();
    // XP2 declaration 0x2c8aa90
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual const GameCore::Player::ComponentID GetCity(int, int) const = 0;  // virtual slot 2
    // No separate body
    virtual const GameCore::Player::ComponentID GetDistrict(int, int) const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
