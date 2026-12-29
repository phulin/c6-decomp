#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Rules::Cities { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Cities {

// XP2 declaration 0x2bd4050
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd40d0
GameCore::Rules::Cities::Instance & Get();
// XP2 declaration 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Player::Instance & kWonderPlayer, const GameCore::Definition::Building & kWonderDefinition, const GameCore::PlotCoord & kWonderLocation);
// XP2 declaration 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Definition::Building & kWonderDefinition);

} // namespace GameCore::Rules::Cities
