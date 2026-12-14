#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

namespace GameCore::Rules::Espionage {

// XP2 declaration 0x2be61f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be7fc0
void AddCityName(Localization::String & szSummary, const GameCore::City::Instance * pkCity);
} // namespace GameCore::Rules::Espionage
