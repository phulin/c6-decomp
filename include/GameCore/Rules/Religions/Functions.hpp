#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Religions {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
GameCore::Rules::Religions::Instance & Get();
} // namespace GameCore::Rules::Religions
