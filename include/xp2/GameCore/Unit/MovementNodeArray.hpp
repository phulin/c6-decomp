#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

// Native base: public Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1, 0> >
class MovementNodeArray {
public:
    // XP2 declaration 0x26aec30
    const GameCore::Unit::MovementNode * GetTurnDest(int iTurn) const;
    // XP2 declaration 0x2ce59b0
    MovementNodeArray();
};

} // namespace xp2::GameCore::Unit
