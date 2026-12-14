#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include <vector>

namespace GameCore::PlayerGreatPeoplePoints::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27dafb0
    Variants1();
    // XP2 declaration 0x27dafe0
    ~Variants1();
    // XP2 declaration 0x27db000
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 & operator=(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &);
private:
    std::vector<c6::FixedPointT<8>> m_axPointsTotal;  // 0x0
    std::vector<c6::FixedPointT<8>> m_axPointsPerTurn;  // 0x18
};

} // namespace GameCore::PlayerGreatPeoplePoints::Reflection
