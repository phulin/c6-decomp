#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

template<> class TPlotCoord2<xp2::Type<"FixedPointT<8>">> {
public:
    // XP2 declaration 0x2cfbc20
    TPlotCoord2();
    // XP2 declaration 0x2cfbe10
    // DWARF: TPlotCoord2(FixedPointT<8> ii, FixedPointT<8> jj);
    TPlotCoord2(xp2::Type<"FixedPointT<8>"> ii, xp2::Type<"FixedPointT<8>"> jj);
    // XP2 declaration 0x2cfbe60
    // DWARF: GameCore::TPlotCoord2<FixedPointT<8> > & operator=(const GameCore::TPlotCoord2<FixedPointT<8> > &);
    TPlotCoord2<xp2::Type<"FixedPointT<8>">> & operator=(const TPlotCoord2<xp2::Type<"FixedPointT<8>">> &);
    // XP2 declaration 0x2cfc510
    // DWARF: bool operator==(const GameCore::TPlotCoord2<FixedPointT<8> > & rhs) const;
    bool operator==(const TPlotCoord2<xp2::Type<"FixedPointT<8>">> & rhs) const;
private:
    xp2::Type<"FixedPointT<8>"> x;  // 0x0
    xp2::Type<"FixedPointT<8>"> y;  // 0x4
};

template<> class TPlotCoord2<xp2::Type<"int">> {
public:
    // XP2 declaration 0x1fcda00
    TPlotCoord2(int ii, int jj);
    // XP2 declaration 0x24249e0
    operator const int *() const;
    // XP2 declaration 0x2ca81a0
    operator int *();
private:
    int x;  // 0x0
    int y;  // 0x4
};

} // namespace xp2::GameCore
