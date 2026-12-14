#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Congress {

class Policy {
protected:
    Policy() = default;
public:
    // XP2 declaration 0x2c4ff30
    Policy(const GameCore::Congress::Policy &);
    // XP2 declaration 0x2c50a50
    Policy(GameCore::Congress::Policy &&);
private:
    int iActivatedTurn;  // 0x8
    int eTargetItem;  // 0xc
    xp2::Type<"Types::StaticArray<int, 64>"> iPlayerVotes;  // 0x10
    int ePassed;  // 0x110
};

} // namespace xp2::GameCore::Congress
