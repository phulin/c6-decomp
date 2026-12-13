#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitTrade::Reflection::Variants1
namespace GameCore::UnitTrade::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2809c90
    Variants1();
    // XP2 declaration 0x2809cb0
    GameCore::UnitTrade::Reflection::Variants1 & operator=(const GameCore::UnitTrade::Reflection::Variants1 &);
    GameCore::Player::CityID m_kOriginTradeCity;  // offset 0x0
    GameCore::Player::CityID m_kDestinationTradeCity;  // offset 0x8
    // No separate body
    bool operator==(const GameCore::UnitTrade::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
