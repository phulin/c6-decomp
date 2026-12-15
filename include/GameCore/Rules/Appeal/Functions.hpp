#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace Simulation::Builder { struct Planting; }

namespace GameCore::Rules::Appeal {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot,
                  const Simulation::Builder::Planting& planting);
} // namespace GameCore::Rules::Appeal
