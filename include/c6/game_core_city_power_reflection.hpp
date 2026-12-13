#pragma once

#if 0 // XP2 scaffold
// GameCore::CityPower::Reflection::FreePowerSource1
namespace GameCore::CityPower::Reflection {
struct FreePowerSource1 {
public:
    // XP2 declaration 0x271d1a0
    FreePowerSource1(const GameCore::CityPower::Reflection::FreePowerSource1 &);
    // XP2 declaration 0x271d3d0
    FreePowerSource1();
    // XP2 declaration 0x271dbe0
    GameCore::CityPower::Reflection::FreePowerSource1 & operator=(const GameCore::CityPower::Reflection::FreePowerSource1 &);
    // XP2 declaration 0x271e6f0
    FreePowerSource1(GameCore::CityPower::Reflection::FreePowerSource1 &&);
    // XP2 declaration 0x271e890
    GameCore::CityPower::Reflection::FreePowerSource1 & operator=(GameCore::CityPower::Reflection::FreePowerSource1 &&);
    GameCore::FixedPoint m_xAmount;  // offset 0x0
    GameCore::FreePowerSourceTypes m_eSource;  // offset 0x4
    int m_iNumUniqueSources;  // offset 0x8
    GameCore::PlotCoord m_kLocation;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityPower::Reflection::GeneratedPowerSource1
namespace GameCore::CityPower::Reflection {
struct GeneratedPowerSource1 {
public:
    // XP2 declaration 0x271d290
    GeneratedPowerSource1(const GameCore::CityPower::Reflection::GeneratedPowerSource1 &);
    // XP2 declaration 0x271d5a0
    GeneratedPowerSource1();
    // XP2 declaration 0x271e470
    GameCore::CityPower::Reflection::GeneratedPowerSource1 & operator=(const GameCore::CityPower::Reflection::GeneratedPowerSource1 &);
    // XP2 declaration 0x271eaf0
    GeneratedPowerSource1(GameCore::CityPower::Reflection::GeneratedPowerSource1 &&);
    // XP2 declaration 0x271ec90
    GameCore::CityPower::Reflection::GeneratedPowerSource1 & operator=(GameCore::CityPower::Reflection::GeneratedPowerSource1 &&);
    GameCore::FixedPoint m_xAmount;  // offset 0x0
    GameCore::ResourceTypes m_eSource;  // offset 0x4
    GameCore::FixedPoint m_xSourceConsumed;  // offset 0x8
    GameCore::Player::CityID m_kToCity;  // offset 0x10
    GameCore::PlotCoord m_kLocation;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityPower::Reflection::RequiredPowerSource1
namespace GameCore::CityPower::Reflection {
struct RequiredPowerSource1 {
public:
    // XP2 declaration 0x271d510
    RequiredPowerSource1();
    // XP2 declaration 0x271e1a0
    GameCore::CityPower::Reflection::RequiredPowerSource1 & operator=(const GameCore::CityPower::Reflection::RequiredPowerSource1 &);
    // XP2 declaration 0x271e2c0
    RequiredPowerSource1(const GameCore::CityPower::Reflection::RequiredPowerSource1 &);
    // XP2 declaration 0x271f360
    RequiredPowerSource1(GameCore::CityPower::Reflection::RequiredPowerSource1 &&);
    // XP2 declaration 0x271f480
    GameCore::CityPower::Reflection::RequiredPowerSource1 & operator=(GameCore::CityPower::Reflection::RequiredPowerSource1 &&);
    GameCore::FixedPoint m_xAmount;  // offset 0x0
    GameCore::BuildingTypes m_eBuildingSource;  // offset 0x4
    GameCore::ProjectTypes m_eProjectSource;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityPower::Reflection::TemporaryPowerSource1
namespace GameCore::CityPower::Reflection {
struct TemporaryPowerSource1 {
public:
    // XP2 declaration 0x271d470
    TemporaryPowerSource1();
    // XP2 declaration 0x271de90
    GameCore::CityPower::Reflection::TemporaryPowerSource1 & operator=(const GameCore::CityPower::Reflection::TemporaryPowerSource1 &);
    // XP2 declaration 0x271dfc0
    TemporaryPowerSource1(const GameCore::CityPower::Reflection::TemporaryPowerSource1 &);
    // XP2 declaration 0x271f030
    TemporaryPowerSource1(GameCore::CityPower::Reflection::TemporaryPowerSource1 &&);
    // XP2 declaration 0x271f160
    GameCore::CityPower::Reflection::TemporaryPowerSource1 & operator=(GameCore::CityPower::Reflection::TemporaryPowerSource1 &&);
    GameCore::FixedPoint m_xAmount;  // offset 0x0
    GameCore::ResourceTypes m_eSource;  // offset 0x4
    GameCore::Player::CityID m_kFromCity;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityPower::Reflection::Variants1
namespace GameCore::CityPower::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2718270
    Variants1();
    // XP2 declaration 0x271d600
    GameCore::CityPower::Reflection::Variants1 & operator=(const GameCore::CityPower::Reflection::Variants1 &);
    GameCore::FixedPoint m_xFreePower;  // offset 0x0
    GameCore::FixedPoint m_xTemporaryPower;  // offset 0x4
    GameCore::FixedPoint m_xRequiredPower;  // offset 0x8
    bool m_bFullyPowered;  // offset 0xc
    bool m_bFullyPoweredByActiveProject;  // offset 0xd
};
}
#endif // XP2 scaffold
