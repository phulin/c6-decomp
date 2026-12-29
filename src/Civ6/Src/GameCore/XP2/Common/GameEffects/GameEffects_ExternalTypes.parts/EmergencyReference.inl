#pragma once

#include "Reconstruction/inc/GameEffects/Functions.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x2938ea0
inline EmergencyReference MakeEmergencyReference(GameCore::PlayerTypes p,
        GameCore::EmergencyTypes r, int i) {
    return {p, r, i};
}

} // namespace GameEffects
