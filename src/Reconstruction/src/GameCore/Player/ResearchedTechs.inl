#pragma once

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::Player::Detail {

template<class Repeated>
inline __attribute__((always_inline)) int CountTechs(
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& known,
    const Repeated& repeats, bool includeRepeated) {
    std::ptrdiff_t count = 0;
    for (bool researched : known) count += researched;
    if (includeRepeated) return static_cast<int>(count) + repeats.get();
    return static_cast<int>(count);
}

} // namespace GameCore::Player::Detail
