#pragma once

#if 0 // XP2 scaffold
// GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure
namespace GameCore::CityCulturalIdentity::Reflection {
struct CityIdentityPressure {
public:
    // XP2 declaration 0x2713060
    CityIdentityPressure();
    // XP2 declaration 0x2713e10
    GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure & operator=(const GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &);
    // XP2 declaration 0x2713f60
    CityIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &);
    // XP2 declaration 0x2714a60
    CityIdentityPressure(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &&);
    // XP2 declaration 0x2714bc0
    GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure & operator=(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::FixedPoint xIdentityPressureTotal;  // offset 0x8
    GameCore::FixedPoint xIdentityPressureFromOwnership;  // offset 0xc
    GameCore::FixedPoint xIdentityPressureFromPopulation;  // offset 0x10
    GameCore::FixedPoint xIdentityPressureFromAges;  // offset 0x14
    GameCore::FixedPoint xIdentityPressureFromModifiers;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure
namespace GameCore::CityCulturalIdentity::Reflection {
struct GovernorIdentityPressure {
public:
    // XP2 declaration 0x2713180
    GovernorIdentityPressure();
    // XP2 declaration 0x2714150
    GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure & operator=(const GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &);
    // XP2 declaration 0x2714280
    GovernorIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &);
    // XP2 declaration 0x2714e30
    GovernorIdentityPressure(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &&);
    // XP2 declaration 0x2714f60
    GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure & operator=(GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::PlayerTypes eGovernorOwner;  // offset 0x8
    GameCore::FixedPoint xIdentityPressureFromGovernor;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure
namespace GameCore::CityCulturalIdentity::Reflection {
struct GreatWorkIdentityPressure {
public:
    // XP2 declaration 0x2713220
    GreatWorkIdentityPressure();
    // XP2 declaration 0x2714440
    GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure & operator=(const GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &);
    // XP2 declaration 0x2714570
    GreatWorkIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &);
    // XP2 declaration 0x27151b0
    GreatWorkIdentityPressure(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &&);
    // XP2 declaration 0x27152e0
    GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure & operator=(GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::PlayerTypes eGreatWorkOwner;  // offset 0x8
    GameCore::FixedPoint xIdentityPressureFromGreatWork;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence
namespace GameCore::CityCulturalIdentity::Reflection {
struct PlayerIdentityPresence {
public:
    // XP2 declaration 0x2712fa0
    PlayerIdentityPresence();
    // XP2 declaration 0x2713b10
    GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence & operator=(const GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &);
    // XP2 declaration 0x2713c40
    PlayerIdentityPresence(const GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &);
    // XP2 declaration 0x27146d0
    PlayerIdentityPresence(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &&);
    // XP2 declaration 0x2714810
    GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence & operator=(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &&);
    GameCore::PlayerTypes ePlayer;  // offset 0x0
    GameCore::FixedPoint xIdentityTotal;  // offset 0x4
    GameCore::FixedPoint xIdentityPerTurn;  // offset 0x8
};
}
#endif // XP2 scaffold
