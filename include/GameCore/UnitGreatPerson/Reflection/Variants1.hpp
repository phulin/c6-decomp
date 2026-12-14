#pragma once

#include "xp2/types.hpp"
#include <string>

namespace GameCore::UnitGreatPerson::Reflection {

// Linux XP2 RVA 0x27f4640 (implicit destructor)
// Linux XP2 RVA 0x28034b0 (implicit default constructor)
// Linux XP2 RVA 0x28034f0 (implicit copy assignment)
class Variants1 {
public:
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // 0x4
    int m_iActionCharges;  // 0x8
    bool m_bHasPassiveEffect;  // 0xc
    std::string m_sPassiveNameText;  // 0x10
    std::string m_sPassiveEffectText;  // 0x18
};

} // namespace GameCore::UnitGreatPerson::Reflection
