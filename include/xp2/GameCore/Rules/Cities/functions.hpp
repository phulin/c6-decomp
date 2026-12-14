#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Rules::Cities {

// XP2 declaration 0x2bd4050
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Player::Instance & kWonderPlayer, const GameCore::Definition::Building & kWonderDefinition, const GameCore::PlotCoord & kWonderLocation);
// XP2 declaration 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Definition::Building & kWonderDefinition);
} // namespace xp2::GameCore::Rules::Cities
