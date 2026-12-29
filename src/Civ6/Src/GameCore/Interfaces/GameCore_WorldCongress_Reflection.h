#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Congress::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_eTarget;
    ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > m_AvailableResolutions;
};

} // namespace GameCore::Congress::Reflection
