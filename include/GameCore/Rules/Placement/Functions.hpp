#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Unit { struct Manager; }
namespace Simulation::SkipTurn { struct Effects; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace GameCore::Rules::Placement {

// XP2 declaration 0x2889810
GameCore::Rules::Placement::Instance & GetInstance();
IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  GameCore::Unit::Manager& units, Simulation::SkipTurn::Effects& reports,
                  const GameCore::Map::Improvement::Yields& plots);
} // namespace GameCore::Rules::Placement
