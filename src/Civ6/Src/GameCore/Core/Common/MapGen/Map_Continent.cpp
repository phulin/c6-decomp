#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Map/Continent.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Continent = 1;

// Linux XP2 RVA 0x2d01750
OStream& operator<<(OStream& stream, const GameCore::Map::Continent::Instance& value) {
    stream << CurrentVersion_Map_Continent;
    stream << value.m_iID;
    stream << value.m_eContinentType;
    stream << value.m_iNumPlots;
    stream << value.m_uiFertility;
    return stream;
}

// Linux XP2 RVA 0x2d017b0
IStream& operator>>(IStream& stream, GameCore::Map::Continent::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_iID;
    stream >> value.m_eContinentType;
    stream >> value.m_iNumPlots;
    stream >> value.m_uiFertility;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "au/GameCore/Map/Continent/Instance.cpp.h"

namespace GameCore::Map::Continent {

// Linux XP2 RVA 0x2d01810
Instance::Instance()
    : m_eContinentType(ContinentTypes::NO_CONTINENT), m_iNumPlots(0), m_uiFertility(0) {}

} // namespace GameCore::Map::Continent

namespace GameCore::Map {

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

// Linux XP2 RVA 0x2d01890
void Continent::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map

namespace GameCore::Map::Continent {

Instance::~Instance() = default;

} // namespace GameCore::Map::Continent
