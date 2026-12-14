#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class Movement {
public:
    // XP2 declaration 0x26677e0
    static GameCore::Trade::Movement & GetInstance();
    // XP2 declaration 0x2c0f420
    Movement();
    // XP2 declaration 0x2c0f440
    ~Movement();
    // XP2 declaration 0x2c10730
    int PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost);
private:
    GameCore::Map::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Trade::Movement::PathFinderArray"> m_kPathFinders;  // 0x8
    unsigned int m_uiMaxPathFinders;  // 0x20
    xp2::Type<"GameCore::Trade::Movement"> ms_kInstance;
};

} // namespace xp2::GameCore::Trade
