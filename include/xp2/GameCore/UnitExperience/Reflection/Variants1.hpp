#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::UnitExperience::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27f4680
    ~Variants1();
    // XP2 declaration 0x28016a0
    GameCore::UnitExperience::Reflection::Variants1 & operator=(const GameCore::UnitExperience::Reflection::Variants1 &);
    // XP2 declaration 0x28016d0
    Variants1();
private:
    int m_iExperience;  // 0x0
    int m_iExperienceForNextLevel;  // 0x4
    int m_iLevel;  // 0x8
    GameCore::UnitExperience::Reflection::NameString m_sVeteranName;  // 0x10
};

} // namespace xp2::GameCore::UnitExperience::Reflection
