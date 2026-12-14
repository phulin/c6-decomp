#pragma once

#include "GameCore/Map/IInstance.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::AI::Operation {

class OperationTarget {
public:
    // XP2 declaration 0x215cc70
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    OperationTarget();
    // XP2 declaration 0x216d740
    GameCore::AI::Operation::OperationTarget & operator=(GameCore::AI::Operation::OperationTarget &&);
    GameCore::AI::Operation::OperationTarget & operator=(const GameCore::AI::Operation::OperationTarget &);
    GameCore::PlayerTypes Enemy;  // 0x0
    GameCore::AI::AiTargetType TargetType;  // 0x4
    Simulation::PlotCoord Location;  // 0x8
    Simulation::PlotCoord Rally;  // 0x10
    GameCore::Player::ComponentID TargetId;  // 0x18
};

} // namespace GameCore::AI::Operation
