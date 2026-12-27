#pragma once

#include "Libraries.hpp"

#include "FGXInt2.hpp"
#include "GameCore/TPlotCoord2.hpp"

namespace GameCore {

struct PlotCoord : public GameCore::TPlotCoord2<int> {
    enum RANGES { INVALID_COORD = -9999, };
    // XP2 declaration 0x1fcce90
    PlotCoord();
    // XP2 declaration 0x1fe6b30
    PlotCoord(int iX, int iY);
    // XP2 declaration 0x2d084f0
    PlotCoord(const FGXInt2 & i2);
    // XP2 declaration 0x1fe4d10
    PlotCoord(const GameCore::PlotCoord & rhs);
    // XP2 declaration 0x1fe2340
    bool IsValid() const;
    // XP2 declaration 0x1fe5510
    void SetInvalid();
};

} // namespace GameCore

namespace GameCore {

// Linux XP2 RVA 0x1fe4d10
inline PlotCoord::PlotCoord(const PlotCoord& rhs) : TPlotCoord2(rhs.x, rhs.y) {}

} // namespace GameCore
