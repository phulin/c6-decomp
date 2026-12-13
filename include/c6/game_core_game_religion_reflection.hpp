#pragma once

#if 0 // XP2 scaffold
// GameCore::GameReligion::Reflection::ReligionEntry1
namespace GameCore::GameReligion::Reflection {
struct ReligionEntry1 {
public:
    // XP2 declaration 0x27674c0
    ~ReligionEntry1();
    // XP2 declaration 0x2767550
    ReligionEntry1();
    // XP2 declaration 0x27677d0
    ReligionEntry1(const GameCore::GameReligion::Reflection::ReligionEntry1 &);
    // XP2 declaration 0x2767c80
    ReligionEntry1(GameCore::GameReligion::Reflection::ReligionEntry1 &&);
    // XP2 declaration 0x2768140
    GameCore::GameReligion::Reflection::ReligionEntry1 & operator=(GameCore::GameReligion::Reflection::ReligionEntry1 &&);
    // XP2 declaration 0x27681c0
    GameCore::GameReligion::Reflection::ReligionEntry1 & operator=(const GameCore::GameReligion::Reflection::ReligionEntry1 &);
    GameCore::ReligionTypes m_eReligion;  // offset 0x0
    GameCore::PlayerTypes m_eFounder;  // offset 0x4
    int m_iTurnFounded;  // offset 0x8
    String::Basic m_szCustomName;  // offset 0x10
    GameCore::GameReligion::BeliefList m_Beliefs;  // offset 0x18
};
}
#endif // XP2 scaffold
