#pragma once

#if 0 // XP2 scaffold
// GameCore::Governor::Reflection::Constants1
namespace GameCore::Governor::Reflection {
struct Constants1 {
public:
    uint m_id;  // offset 0x0
    GameCore::GovernorTypes m_eTypeIndex;  // offset 0x4
    GameCore::PlayerTypes m_eOriginalOwner;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Governor::Reflection::Variants1
namespace GameCore::Governor::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x276d020
    Variants1();
    // XP2 declaration 0x276d060
    ~Variants1();
    // XP2 declaration 0x27d8520
    GameCore::Governor::Reflection::Variants1 & operator=(const GameCore::Governor::Reflection::Variants1 &);
    // XP2 declaration 0x27d86d0
    Variants1(const GameCore::Governor::Reflection::Variants1 &);
    // XP2 declaration 0x27d8940
    Variants1(GameCore::Governor::Reflection::Variants1 &&);
    // XP2 declaration 0x27d8a40
    GameCore::Governor::Reflection::Variants1 & operator=(GameCore::Governor::Reflection::Variants1 &&);
    int m_iGovernorID;  // offset 0x0
    GameCore::GovernorTypes m_eGovernorType;  // offset 0x4
    String::Basic m_sGovernorName;  // offset 0x8
    GameCore::Player::CityID m_AssignedCityID;  // offset 0x10
    GameCore::PlayerTypes m_eOwningPlayer;  // offset 0x18
    int m_iTurnsOnSite;  // offset 0x1c
    int m_iCulturalPressure;  // offset 0x20
    bool m_bIsEstablished;  // offset 0x24
    bool m_bGovernCityState;  // offset 0x25
    bool m_bAssignToMajor;  // offset 0x26
    int m_iTurnsToEstablish;  // offset 0x28
    int m_iNeutralizedTurns;  // offset 0x2c
    // No separate body
    bool operator==(const GameCore::Governor::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
