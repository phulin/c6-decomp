#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Unit {

// Native base: public Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1, 0> >
class MovementNodeArray {
public:
    // XP2 declaration 0x27b3a90
    MovementNodeArray();
    // XP2 declaration 0x2805f20
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int iTurn) const;
};

} // namespace xp2::GameCore::Cache::Unit
