#pragma once

#include "Libraries.hpp"

#include "GameCore/UnitAbilityTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::UnitAbility::Reflection {

struct Variants1 {
    ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > m_aAbilities;
    bool operator==(const GameCore::UnitAbility::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitAbility::Reflection
