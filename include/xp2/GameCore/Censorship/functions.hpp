#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Censorship {

// XP2 declaration 0x2d32200
bool IsCivilizationAllowed(GameCore::Definition::CivilizationReference hCiv);
// XP2 declaration 0x2d32210
bool IsTargetedGUID(const xp2::Types::GUID & kGUID);
} // namespace xp2::GameCore::Censorship
