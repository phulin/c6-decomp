#pragma once

#include "Libraries.hpp"

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Map/Area/Boundaries.hpp"
#include "uint.hpp"

namespace GameCore {

struct ContinentStartInfo {
    GameCore::ContinentTypes m_eContinent;
    GameCore::IDType m_iLandmassID;
    unsigned int m_uiFertility;
    int m_iPlotCount;
    GameCore::Map::Area::Boundaries m_Boundaries;
    // XP2 declaration 0x2d130f0
    ContinentStartInfo();
};

} // namespace GameCore
