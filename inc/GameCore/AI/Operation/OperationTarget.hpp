#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI::Operation {

struct OperationTarget {
    GameCore::PlayerTypes Enemy;
    GameCore::AI::AiTargetType TargetType;
    GameCore::PlotCoord Location;
    GameCore::PlotCoord Rally;
    GameCore::Player::ComponentID TargetId;
    // XP2 declaration 0x215e040
    OperationTarget();
    // XP2 declaration 0x215cc70
    AutoVariableString toString() const;
};

} // namespace GameCore::AI::Operation
