#pragma once

#include "Localization/String.hpp"

#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Espionage {

IInstance* Create(const std::shared_ptr<Simulation::Components::RuleSlot>& slot);
// XP2 declaration 0x2be7fc0
void AddCityName(Localization::String & szSummary, const GameCore::City::Instance * pkCity);
} // namespace GameCore::Rules::Espionage
