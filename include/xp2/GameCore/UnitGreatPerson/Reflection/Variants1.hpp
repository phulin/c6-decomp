#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::UnitGreatPerson::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27f4640
    ~Variants1();
    // XP2 declaration 0x28034b0
    Variants1();
    // XP2 declaration 0x28034f0
    GameCore::UnitGreatPerson::Reflection::Variants1 & operator=(const GameCore::UnitGreatPerson::Reflection::Variants1 &);
private:
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // 0x4
    int m_iActionCharges;  // 0x8
    bool m_bHasPassiveEffect;  // 0xc
    String::Basic m_sPassiveNameText;  // 0x10
    String::Basic m_sPassiveEffectText;  // 0x18
};

} // namespace xp2::GameCore::UnitGreatPerson::Reflection
