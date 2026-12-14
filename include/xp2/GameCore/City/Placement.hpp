#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Placement {
public:
    class Parameters;
};

class Placement::Parameters {
public:
    // XP2 declaration 0x263d9b0
    Parameters();
    // XP2 declaration 0x28bcf00
    Parameters(const GameCore::PlotCoord & kWhere);
private:
    GameCore::PlotCoord m_kWhere;  // 0x0
};

} // namespace xp2::GameCore::City
