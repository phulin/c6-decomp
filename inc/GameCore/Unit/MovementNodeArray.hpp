#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { struct MovementNode; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Unit {

class MovementNodeArray : public ::Types::Vector<GameCore::Unit::MovementNode, ::Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x26aec30
    const GameCore::Unit::MovementNode * GetTurnDest(int iTurn) const;
    MovementNodeArray();
};

} // namespace GameCore::Unit

namespace GameCore::Unit {

// Linux XP2 RVA 0x2ce59b0
[[gnu::used]] inline MovementNodeArray::MovementNodeArray() = default;

} // namespace GameCore::Unit
