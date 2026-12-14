#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::UnitAbility::Reflection {

// Linux XP2 RVA 0x27f4630 (implicit destructor)
// Linux XP2 RVA 0x27fb120 (implicit default constructor)
// Linux XP2 RVA 0x27fb130 (implicit copy assignment)
class Variants1 {
public:
    ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0>> m_aAbilities;  // 0x0
};

} // namespace GameCore::UnitAbility::Reflection
