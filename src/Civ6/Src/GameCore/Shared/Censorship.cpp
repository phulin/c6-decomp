#include "Reconstruction/inc/GameCore/Censorship/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Censorship {

// Linux XP2 RVA 0x2d32200
bool IsCivilizationAllowed(GameCore::Definition::CivilizationReference hCiv) {
    return hCiv != nullptr;
}

// Linux XP2 RVA 0x2d32210
bool IsTargetedGUID(const ::Types::GUID &) {
    return false;
}

} // namespace GameCore::Censorship
