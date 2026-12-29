#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::Map {
inline void Continent::Instance::ChangeFertility(unsigned int uiDelta) {
    m_uiFertility += uiDelta;
}
}
namespace GameCore::Map {
inline const GameCore::Map::Area::Boundaries & Continent::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
namespace GameCore::Map {
inline void Continent::Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_eContinentType = static_cast<ContinentTypes>(-1);
    m_iNumPlots = 0;
    m_uiFertility = 0;
}
}
