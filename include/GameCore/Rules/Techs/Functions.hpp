#pragma once

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Techs {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
GameCore::Rules::Techs::Instance & Get();
} // namespace GameCore::Rules::Techs
