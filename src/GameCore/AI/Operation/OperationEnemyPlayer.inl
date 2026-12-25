#pragma once

#include "GameCore/AI/Operation/Operation.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x208e9c0
inline const GameCore::PlayerTypes Operation::GetEnemyPlayer() const {
    return m_target.get().Enemy;
}

} // namespace GameCore::AI::Operation
