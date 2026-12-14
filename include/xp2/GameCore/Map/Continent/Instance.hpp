#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Continent {

class Instance {
public:
    // XP2 declaration 0x2d01810
    Instance();
    // XP2 declaration 0x2d01830
    ~Instance();
    // XP2 declaration 0x2d01840
    void Initialize(int iID, bool bWater);
private:
    int m_iID;  // 0x0
    GameCore::ContinentTypes m_eContinentType;  // 0x4
    int m_iNumPlots;  // 0x8
    unsigned int m_uiFertility;  // 0xc
    GameCore::Map::Area::Boundaries m_Boundaries;  // 0x10
};

} // namespace xp2::GameCore::Map::Continent
