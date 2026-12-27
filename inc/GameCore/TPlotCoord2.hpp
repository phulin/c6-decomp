#pragma once

#include "Libraries.hpp"

#include "TFGXInt2.hpp"

namespace GameCore {

template<class Component_T>
struct TPlotCoord2 {
    Component_T x;
    Component_T y;
    // XP2 declaration 0x2cfbc20
    TPlotCoord2();
    // XP2 declaration 0x1fcda00
    // XP2 declaration 0x2cfbe10
    TPlotCoord2(Component_T ii, Component_T jj);
    // XP2 declaration 0x1fe29c0
    // XP2 declaration 0x2cfc510
    bool operator==(const TPlotCoord2 & rhs) const;
    // XP2 declaration 0x2127f00
    bool operator!=(const TPlotCoord2 & rhs) const;
    TPlotCoord2 operator*(TPlotCoord2) const;
    TPlotCoord2 operator*(Component_T) const;
    TPlotCoord2 operator+(TPlotCoord2) const;
    // XP2 declaration 0x2d03240
    TPlotCoord2 operator-(TPlotCoord2 rhs) const;
    TPlotCoord2 & operator*=(const TPlotCoord2 &);
    TPlotCoord2 & operator*=(Component_T);
    TPlotCoord2 & operator+=(Component_T);
    // XP2 declaration 0x2d027b0
    TPlotCoord2 & operator+=(const TPlotCoord2 & rhs);
    TPlotCoord2 & operator-=(const TPlotCoord2 &);
    // XP2 declaration 0x2c482f0
    void set(Component_T ii, Component_T jj);
    Component_T length_sqr() const;
    // XP2 declaration 0x2ca81a0
    operator Component_T *();
    // XP2 declaration 0x24249e0
    operator const Component_T *() const;
    TFGXInt2<Component_T > ToFGX() const;
};

} // namespace GameCore
