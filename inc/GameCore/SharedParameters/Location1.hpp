#pragma once

#include "Libraries.hpp"

#include "GameCore/PlotCoord.hpp"

namespace GameCore::SharedParameters {

struct Location1 {
protected:
    GameCore::PlotCoord kLocation1;
public:
    // XP2 declaration 0x281fc10
    GameCore::PlotCoord AsLocation1() const;
    // XP2 declaration 0x2da10b0
    void SetAsLocation1(const GameCore::PlotCoord & kLocation);
    void SetAsLocation1(int, int);
    void SetX1(int);
    void SetY1(int);
};

} // namespace GameCore::SharedParameters
