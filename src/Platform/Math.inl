#pragma once

namespace Platform {

template<class T>
// Linux XP2 RVA 0x1fe7390
// Linux XP2 RVA 0x2426e50
const T& Min(const T& lhs, const T& rhs) {
    return lhs < rhs ? lhs : rhs;
}

template<class T>
// Linux XP2 RVA 0x1fe73c0
// Linux XP2 RVA 0x2426e40
// Linux XP2 RVA 0x28e91e0
const T& Max(const T& lhs, const T& rhs) {
    return lhs > rhs ? lhs : rhs;
}

} // namespace Platform
