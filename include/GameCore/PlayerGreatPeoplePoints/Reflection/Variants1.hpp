#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "Types/Vector.hpp"

namespace GameCore::PlayerGreatPeoplePoints::Reflection {

class Variants1 {
public:
    Variants1();
    ~Variants1();
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 & operator=(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &);

    Types::Vector<c6::FixedPointT<8>, Types::LinearAlloc::Default<1, 0>> m_axPointsTotal;  // 0x0
    Types::Vector<c6::FixedPointT<8>, Types::LinearAlloc::Default<1, 0>> m_axPointsPerTurn;  // 0x18
};

} // namespace GameCore::PlayerGreatPeoplePoints::Reflection
