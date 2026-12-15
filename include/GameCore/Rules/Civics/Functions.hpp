#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Civics {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
GameCore::Rules::Civics::Instance & Get();
} // namespace GameCore::Rules::Civics
