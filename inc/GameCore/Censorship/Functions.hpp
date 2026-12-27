#pragma once

#include "Libraries.hpp"

#include "GameCore/Definition/CivilizationReference.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Censorship {

// XP2 declaration 0x2d32200
bool IsCivilizationAllowed(GameCore::Definition::CivilizationReference hCiv);
// XP2 declaration 0x2d32210
bool IsTargetedGUID(const ::Types::GUID & kGUID);

} // namespace GameCore::Censorship
