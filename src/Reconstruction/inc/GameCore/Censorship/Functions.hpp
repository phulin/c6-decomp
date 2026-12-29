#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Censorship {

// XP2 declaration 0x2d32200
bool IsCivilizationAllowed(GameCore::Definition::CivilizationReference hCiv);
// XP2 declaration 0x2d32210
bool IsTargetedGUID(const ::Types::GUID & kGUID);

} // namespace GameCore::Censorship
