#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include <type_traits>

namespace GameCore {

// Linux XP2 RVA 0x2cfbc20
template<class T>
TPlotCoord2<T>::TPlotCoord2() {
    x = y = 0;
}

// Linux XP2 template TPlotCoord2.TPlotCoord2
// Linux XP2 RVA 0x1fcda00
// Linux XP2 RVA 0x2cfbe10
template<class T>
TPlotCoord2<T>::TPlotCoord2(T ii, T jj) {
    x = ii;
    y = jj;
}

// The generated type uses implicit memberwise assignment.
// Linux XP2 template TPlotCoord2.operator=

// Linux XP2 template TPlotCoord2.data
// Linux XP2 RVA 0x2ca81a0
template<class T>
TPlotCoord2<T>::operator T*() { return &x; }

// Linux XP2 RVA 0x24249e0
template<class T>
TPlotCoord2<T>::operator const T*() const { return &x; }

// Linux XP2 RVA 0x2c482f0
template<class T>
void TPlotCoord2<T>::set(T ii, T jj) {
    x = ii;
    y = jj;
}

// Linux XP2 template TPlotCoord2.operator==
// Linux XP2 RVA 0x1fe29c0
// Linux XP2 RVA 0x2cfc510
template<class T>
bool TPlotCoord2<T>::operator==(const TPlotCoord2& rhs) const {
    return rhs.x == x && rhs.y == y;
}

// Linux XP2 RVA 0x2127f00
template<class T>
bool TPlotCoord2<T>::operator!=(const TPlotCoord2& rhs) const { return !(*this == rhs); }

// Linux XP2 RVA 0x2d027b0
template<class T>
TPlotCoord2<T>& TPlotCoord2<T>::operator+=(const TPlotCoord2& rhs) {
    using U = std::make_unsigned_t<T>;
    x = T(U(x) + U(rhs.x));
    y = T(U(y) + U(rhs.y));
    return *this;
}

// Linux XP2 RVA 0x2d03240
template<class T>
TPlotCoord2<T> TPlotCoord2<T>::operator-(TPlotCoord2 rhs) const {
    using U = std::make_unsigned_t<T>;
    rhs.x = T(U(x) - U(rhs.x));
    rhs.y = T(U(y) - U(rhs.y));
    return rhs;
}

} // namespace GameCore
