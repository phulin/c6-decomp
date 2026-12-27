#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Congress::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_eTarget;
    ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > m_AvailableResolutions;
};

} // namespace GameCore::Congress::Reflection
