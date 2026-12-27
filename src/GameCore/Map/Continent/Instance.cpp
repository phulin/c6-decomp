#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Continent {

// Linux XP2 RVA 0x2d01810
Instance::Instance()
    : m_eContinentType(ContinentTypes::NO_CONTINENT), m_iNumPlots(0), m_uiFertility(0) {}

// Linux XP2 RVA 0x2d01830
Instance::~Instance() = default;

} // namespace GameCore::Map::Continent

namespace GameCore::Map {

// Linux XP2 RVA 0x2d01840
void Continent::Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_eContinentType = static_cast<ContinentTypes>(-1);
    m_iNumPlots = 0;
    m_uiFertility = 0;
}

// Linux XP2 RVA 0x2d01860
GameCore::ContinentTypes Continent::Instance::GetContinentType() const {
    return m_eContinentType;
}

// Linux XP2 RVA 0x2d01870
void Continent::Instance::SetContinentType(const GameCore::ContinentTypes eContinent) {
    m_eContinentType = eContinent;
}

// Linux XP2 RVA 0x2d01880
void Continent::Instance::ChangePlotCount(int iChange) {
    if (iChange) m_iNumPlots += iChange;
}

// Linux XP2 RVA 0x2d12ff0
void Continent::Instance::ChangeFertility(unsigned int uiDelta) {
    m_uiFertility += uiDelta;
}

// Linux XP2 RVA 0x2cc4af0
const GameCore::Map::Area::Boundaries & Continent::Instance::GetBoundaries() const {
    return m_Boundaries;
}

// Linux XP2 RVA 0x2d01890
void Continent::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map
