#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Governments {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
GameCore::Rules::Governments::Instance & Get();
} // namespace GameCore::Rules::Governments
