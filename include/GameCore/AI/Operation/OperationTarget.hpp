#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "c6/blocking.hpp"

namespace GameCore::AI::Operation {

class OperationTarget {
public:
    // XP2 declaration 0x215cc70
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x215e040
    OperationTarget();
    // XP2 declaration 0x216d740
    GameCore::AI::Operation::OperationTarget & operator=(GameCore::AI::Operation::OperationTarget &&);
    // XP2 declaration 0x216fdb0
    GameCore::AI::Operation::OperationTarget & operator=(const GameCore::AI::Operation::OperationTarget &);
private:
    GameCore::PlayerTypes Enemy;  // 0x0
    GameCore::AI::AiTargetType TargetType;  // 0x4
    GameCore::PlotCoord Location;  // 0x8
    GameCore::PlotCoord Rally;  // 0x10
    GameCore::Player::ComponentID TargetId;  // 0x18
};

} // namespace GameCore::AI::Operation
