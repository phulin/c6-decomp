#pragma once

#include "GameCore/Cache/Unit/MovementNode.hpp"

#include <vector>

namespace GameCore::Cache::Unit {

// Native base: public Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1, 0> >
class MovementNodeArray : public std::vector<MovementNode> {
public:
    MovementNodeArray();
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int iTurn) const;
};

} // namespace GameCore::Cache::Unit
