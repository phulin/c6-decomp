#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Landmass {

class Container {
public:
    // XP2 declaration 0x2a48f50
    ~Container();
    // XP2 declaration 0x2ceebd0
    int GetCountOfSize(int iPlotCount, bool bMustBeLand) const;
    // XP2 declaration 0x2ceecb0
    int GetSizeNthSmallest(int n, bool bMustBeLand) const;
    // XP2 declaration 0x2ceee70
    const GameCore::Map::Landmass::Instance * First(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2ceee90
    GameCore::Map::Landmass::Instance * First(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2ceeeb0
    const GameCore::Map::Landmass::Instance * Next(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2ceeed0
    GameCore::Map::Landmass::Instance * Next(int * pIterIdx, bool bRev);
private:
    GameCore::Map::Instance * m_pkParent;  // 0x0
    GameCore::Map::Landmass::LandmassArray m_kLandmasses;  // 0x8
};

} // namespace xp2::GameCore::Map::Landmass
