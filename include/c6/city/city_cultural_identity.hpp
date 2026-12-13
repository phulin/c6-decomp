#pragma once

#if 0 // XP2 scaffold
// GameCore::City::GovernorIdentityPressure
namespace GameCore::City {
struct GovernorIdentityPressure {
public:
    // XP2 declaration 0x2879450
    GovernorIdentityPressure();
    // XP2 declaration 0x28794e0
    GovernorIdentityPressure(const GameCore::City::GovernorIdentityPressure &);
    // XP2 declaration 0x2879620
    GovernorIdentityPressure(GameCore::City::GovernorIdentityPressure &&);
    // XP2 declaration 0x2879660
    GameCore::City::GovernorIdentityPressure & operator=(const GameCore::City::GovernorIdentityPressure &);
    // XP2 declaration 0x28797e0
    GameCore::City::GovernorIdentityPressure & operator=(GameCore::City::GovernorIdentityPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::PlayerTypes eGovernorOwner;  // offset 0x8
    GameCore::FixedPoint xIdentityPressureFromGovernor;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GreatWorkIdentityPressure
namespace GameCore::City {
struct GreatWorkIdentityPressure {
public:
    // XP2 declaration 0x2879980
    GreatWorkIdentityPressure();
    // XP2 declaration 0x28799d0
    GreatWorkIdentityPressure(const GameCore::City::GreatWorkIdentityPressure &);
    // XP2 declaration 0x2879b10
    GreatWorkIdentityPressure(GameCore::City::GreatWorkIdentityPressure &&);
    // XP2 declaration 0x2879b50
    GameCore::City::GreatWorkIdentityPressure & operator=(const GameCore::City::GreatWorkIdentityPressure &);
    // XP2 declaration 0x2879cd0
    GameCore::City::GreatWorkIdentityPressure & operator=(GameCore::City::GreatWorkIdentityPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::PlayerTypes eGreatWorkOwner;  // offset 0x8
    GameCore::FixedPoint xIdentityPressureFromGreatWork;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::PlayerIdentityPresence
namespace GameCore::City {
struct PlayerIdentityPresence {
public:
    // XP2 declaration 0x28791d0
    PlayerIdentityPresence();
    // XP2 declaration 0x287bec0
    PlayerIdentityPresence(GameCore::City::PlayerIdentityPresence &&);
    // XP2 declaration 0x287c030
    GameCore::City::PlayerIdentityPresence & operator=(GameCore::City::PlayerIdentityPresence &&);
    // XP2 declaration 0x287e720
    GameCore::City::PlayerIdentityPresence & operator=(const GameCore::City::PlayerIdentityPresence &);
    // XP2 declaration 0x287e7e0
    PlayerIdentityPresence(const GameCore::City::PlayerIdentityPresence &);
    GameCore::PlayerTypes ePlayer;  // offset 0x0
    GameCore::FixedPoint xIdentityTotal;  // offset 0x4
    bool bRejectedCity;  // offset 0x8
    // XP2 declaration 0x28793f0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::PlayerTotalIdentityPressure
namespace GameCore::City {
struct PlayerTotalIdentityPressure {
public:
    // XP2 declaration 0x28792a0
    PlayerTotalIdentityPressure();
    // XP2 declaration 0x287f550
    PlayerTotalIdentityPressure(GameCore::City::PlayerTotalIdentityPressure &&);
    // XP2 declaration 0x287f580
    PlayerTotalIdentityPressure(const GameCore::City::PlayerTotalIdentityPressure &);
    // XP2 declaration 0x287f6c0
    GameCore::City::PlayerTotalIdentityPressure & operator=(const GameCore::City::PlayerTotalIdentityPressure &);
    // XP2 declaration 0x287f760
    GameCore::City::PlayerTotalIdentityPressure & operator=(GameCore::City::PlayerTotalIdentityPressure &&);
    GameCore::PlayerTypes ePlayer;  // offset 0x0
    GameCore::FixedPoint xIdentityPressure;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::WonderIdentityPressure
namespace GameCore::City {
struct WonderIdentityPressure {
public:
    // XP2 declaration 0x2879e70
    WonderIdentityPressure();
    // XP2 declaration 0x2879ec0
    WonderIdentityPressure(const GameCore::City::WonderIdentityPressure &);
    // XP2 declaration 0x287a000
    WonderIdentityPressure(GameCore::City::WonderIdentityPressure &&);
    // XP2 declaration 0x287a040
    GameCore::City::WonderIdentityPressure & operator=(const GameCore::City::WonderIdentityPressure &);
    // XP2 declaration 0x287a1d0
    GameCore::City::WonderIdentityPressure & operator=(GameCore::City::WonderIdentityPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::PlayerTypes eWonderOwner;  // offset 0x8
    GameCore::FixedPoint xIdentityPressureFromWonder;  // offset 0xc
};
}
#endif // XP2 scaffold
