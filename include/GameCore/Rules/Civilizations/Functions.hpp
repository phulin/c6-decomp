#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Civilizations {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
GameCore::Rules::Civilizations::Instance & Get();
} // namespace GameCore::Rules::Civilizations
