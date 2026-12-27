#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Unit { struct MovementNode; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Unit {

class MovementNodeArray : public ::Types::Vector<GameCore::Cache::Unit::MovementNode, ::Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x2805f20
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int iTurn) const;
    MovementNodeArray();
};

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b3a90
[[gnu::used]] inline MovementNodeArray::MovementNodeArray() = default;

} // namespace GameCore::Cache::Unit
