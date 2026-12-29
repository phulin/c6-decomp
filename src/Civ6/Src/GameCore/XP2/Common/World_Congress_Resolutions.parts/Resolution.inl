#pragma once

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"

namespace GameCore::Congress {

// Linux XP2 RVA 0x204bb50
inline GameCore::ResolutionTypes Resolution::GetResolutionType() const {
    return eResolution;
}

// Linux XP2 RVA 0x280cd40
inline int Resolution::GetSelectedOption() const {
    const auto index = static_cast<int64_t>(eWinningPlayer);
    return static_cast<uint>(index) < 64 ? iSelectedOption[static_cast<size_t>(index)] : -1;
}

} // namespace GameCore::Congress
