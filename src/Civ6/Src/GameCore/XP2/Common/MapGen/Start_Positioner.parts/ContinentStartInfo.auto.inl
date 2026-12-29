#pragma once
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
namespace GameCore {
inline ContinentStartInfo::ContinentStartInfo()
    : m_eContinent(static_cast<ContinentTypes>(-1)), m_iLandmassID(~0u), m_uiFertility(0), m_iPlotCount(0) {}
}
