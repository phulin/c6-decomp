#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::PlayerGreatPeoplePoints::Reflection {

struct Variants1 {
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axPointsTotal;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axPointsPerTurn;
    bool operator==(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &) const;
};

} // namespace GameCore::PlayerGreatPeoplePoints::Reflection
