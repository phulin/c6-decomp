#pragma once

#include "GameCore/Congress/Resolution.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x204bb50
inline GameCore::ResolutionTypes Resolution::GetResolutionType() const {
    return eResolution;
}

} // namespace GameCore::Congress
