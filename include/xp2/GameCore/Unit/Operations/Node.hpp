#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/Operation.hpp"

namespace xp2::GameCore::Unit::Operations {

class Node : public GameCore::Unit::Operations::Operation {
public:
    // XP2 declaration 0x2bea5d0
    GameCore::Unit::Operations::Node & operator=(GameCore::Unit::Operations::Node &&);
    // XP2 declaration 0x2c3eef0
    Node(GameCore::Unit::Operations::Node &&);
    // XP2 declaration 0x2da4200
    Node(const GameCore::Unit::Operations::Node &);
    // XP2 declaration 0x2da6a40
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2dba540
    GameCore::Unit::Operations::Node & operator=(const GameCore::Unit::Operations::Node &);
private:
    int iPushTurn;  // 0x1c
    xp2::Type<"GameCore::Unit::Operations::PreOperationState"> kPreOperationState;  // 0x20
};

} // namespace xp2::GameCore::Unit::Operations
