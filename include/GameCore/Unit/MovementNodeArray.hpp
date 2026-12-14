#pragma once

#include "c6/unit_lifetime/unit_lifetime.hpp"

#include <vector>

namespace GameCore::Unit {

// Native base: public Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1, 0> >
class MovementNodeArray : public std::vector<MovementNode> {
public:
    const GameCore::Unit::MovementNode * GetTurnDest(int iTurn) const;
    MovementNodeArray();
};

} // namespace GameCore::Unit
