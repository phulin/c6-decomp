#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace Simulation::DistrictConstruction { struct World; }

namespace GameCore::Rules::Cities {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  const Simulation::DistrictConstruction::World& sites);
// XP2 declaration 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Player::Instance & kWonderPlayer, const GameCore::Definition::Building & kWonderDefinition, const GameCore::PlotCoord & kWonderLocation);
// XP2 declaration 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(const GameCore::Player::Instance & kToPlayer, const GameCore::Definition::Building & kWonderDefinition);
} // namespace GameCore::Rules::Cities
