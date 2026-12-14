#pragma once

#include "XP2/Types.hpp"
#include <EASTL/vector.h>

namespace GameCore::GameReligion::Reflection {

class ReligionEntry1 {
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
private:
    GameCore::ReligionTypes m_eReligion;  // 0x0
    GameCore::PlayerTypes m_eFounder;  // 0x4
    int m_iTurnFounded;  // 0x8
    String::Basic m_szCustomName;  // 0x10
    GameCore::GameReligion::BeliefList m_Beliefs;  // 0x18
};

} // namespace GameCore::GameReligion::Reflection
