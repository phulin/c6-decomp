#pragma once

#if 0 // XP2 scaffold
// GameCore::City::Reflection::Constants1
namespace GameCore::City::Reflection {
struct Constants1 {
public:
    // XP2 declaration 0x2718050
    Constants1();
    uint m_id;  // offset 0x0
    GameCore::PlotCoord m_kLocation;  // offset 0x4
    GameCore::PlayerTypes m_eOriginalOwner;  // offset 0xc
    bool m_bOriginalCapital;  // offset 0x10
    // No separate body
    bool operator==(const GameCore::City::Reflection::Constants1 &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Reflection::Variants1
namespace GameCore::City::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2718060
    Variants1();
    // XP2 declaration 0x2718760
    ~Variants1();
    // XP2 declaration 0x271b400
    GameCore::City::Reflection::Variants1 & operator=(const GameCore::City::Reflection::Variants1 &);
    GameCore::PlayerTypes m_eOwner;  // offset 0x0
    GameCore::PlayerTypes m_eOwnerBeforeOccupation;  // offset 0x4
    int m_iPopulation;  // offset 0x8
    String::Basic m_szName;  // offset 0x10
    bool m_bCapital;  // offset 0x18
    bool m_bDelayedDeath;  // offset 0x19
    bool m_bTransferring;  // offset 0x1a
    bool m_bOccupied;  // offset 0x1b
    // No separate body
    bool operator==(const GameCore::City::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
