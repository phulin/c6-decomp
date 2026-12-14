#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class PlayerRandomDamageArray {
public:
    // XP2 declaration 0x2974b50
    ~PlayerRandomDamageArray();
private:
    xp2::Type<"Types::StaticArray<Types::StaticArray<int, 19>, 64>"> vValues;  // 0x0
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_DistrictsPillaged;  // 0x1300
};

} // namespace xp2::GameCore::Game
