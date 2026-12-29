#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::UnitAbility::Reflection {

struct Variants1 {
    ::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > m_aAbilities;
    bool operator==(const GameCore::UnitAbility::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitAbility::Reflection
