#pragma once

#include "GameCore/Emergency/Instance.hpp"

namespace GameCore::Emergency {

// Linux XP2 RVA 0x208e950
inline bool Instance::IsComplete() const {
    return bComplete;
}

// Linux XP2 RVA 0x2c4f5c0
inline bool Instance::IsExpired() const {
    return bExpired;
}

// Linux XP2 RVA 0x2c4f800
inline int Instance::GetEndingTurn() const { return iEndingTurn; }

} // namespace GameCore::Emergency
