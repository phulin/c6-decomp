#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace Simulation::DistrictConstruction { struct World; }
namespace Simulation::Reporting { struct Recipient; }
namespace GameCore::Configuration::Game { struct Instance; }
namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace GameCore::Rules::Cities {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  const Simulation::DistrictConstruction::World& sites);
void SendWonderCompletedByMetPlayerNotification(const Simulation::Reporting::Recipient& recipient,
                                                const GameCore::Player::Instance& kToPlayer,
                                                const GameCore::Player::Instance& kWonderPlayer,
                                                const GameCore::Configuration::Game::Instance& config,
                                                const GameCore::Map::Player::Visibility::Manager& visibility,
                                                const GameCore::Definition::Building& kWonderDefinition,
                                                const GameCore::PlotCoord& kWonderLocation);
void SendWonderCompletedByUnmetPlayerNotification(const Simulation::Reporting::Recipient& recipient,
                                                  const GameCore::Player::Instance& kToPlayer,
                                                  const GameCore::Definition::Building& kWonderDefinition);
} // namespace GameCore::Rules::Cities
