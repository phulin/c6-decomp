#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Rules::Espionage {

// XP2 declaration 0x2be61f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be7fc0
void AddCityName(xp2::Type<"Localization::String"> & szSummary, const GameCore::City::Instance * pkCity);
} // namespace xp2::GameCore::Rules::Espionage
