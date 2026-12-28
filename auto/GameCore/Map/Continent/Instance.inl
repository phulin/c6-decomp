#pragma once
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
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
namespace GameCore::Map::Continent {
inline Instance::~Instance() = default;
}
