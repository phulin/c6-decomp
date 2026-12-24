#include "GameCore/Censorship/Functions.hpp"
#include "Types/guid_t.hpp"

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
