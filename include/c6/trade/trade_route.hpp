#pragma once

#if 0 // XP2 scaffold
// GameCore::Trade::CityRouteInfo
namespace GameCore::Trade {
struct CityRouteInfo {
public:
    // XP2 declaration 0x2bfd750
    CityRouteInfo();
    // XP2 declaration 0x2bfd7c0
    ~CityRouteInfo();
    // XP2 declaration 0x2c03ba0  stock constructor
    CityRouteInfo(const GameCore::Trade::CityRouteInfo &);
    // XP2 declaration 0x2c03d90
    CityRouteInfo(GameCore::Trade::CityRouteInfo &&);
    // XP2 declaration 0x2c03de0
    GameCore::Trade::CityRouteInfo & operator=(const GameCore::Trade::CityRouteInfo &);
    // XP2 declaration 0x2c03f90
    GameCore::Trade::CityRouteInfo & operator=(GameCore::Trade::CityRouteInfo &&);
    GameCore::Trade::Route m_kRoute;  // offset 0x0
    GameCore::Player::CityID m_kOriginCity;  // offset 0x70
    GameCore::Player::CityID m_kDestinationCity;  // offset 0x78
};
}
#endif // XP2 scaffold
