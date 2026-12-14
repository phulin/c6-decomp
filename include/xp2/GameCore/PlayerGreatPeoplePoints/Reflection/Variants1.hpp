#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::PlayerGreatPeoplePoints::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27dafb0
    Variants1();
    // XP2 declaration 0x27dafe0
    ~Variants1();
    // XP2 declaration 0x27db000
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 & operator=(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &);
private:
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axPointsTotal;  // 0x0
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_axPointsPerTurn;  // 0x18
};

} // namespace xp2::GameCore::PlayerGreatPeoplePoints::Reflection
