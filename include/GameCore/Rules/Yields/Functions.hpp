#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Yields {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
} // namespace GameCore::Rules::Yields
