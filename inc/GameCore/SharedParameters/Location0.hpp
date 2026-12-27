#pragma once

#include "Libraries.hpp"

#include "GameCore/PlotCoord.hpp"

namespace GameCore::SharedParameters {

struct Location0 {
protected:
    GameCore::PlotCoord kLocation0;
public:
    // XP2 declaration 0x2705c50
    GameCore::PlotCoord AsLocation() const;
    // XP2 declaration 0x281fc00
    GameCore::PlotCoord AsLocation0() const;
    // XP2 declaration 0x281acb0
    void SetAsLocation(const GameCore::PlotCoord & kLocation) noexcept;
    // XP2 declaration 0x2d9c9c0
    void SetAsLocation(int iX, int iY);
    // XP2 declaration 0x2da10a0
    void SetAsLocation0(const GameCore::PlotCoord & kLocation);
    void SetAsLocation0(int, int);
    void SetX0(int);
    void SetY0(int);
};

} // namespace GameCore::SharedParameters
