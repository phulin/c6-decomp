#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Map/Landmass.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Landmass = 1;

// Linux XP2 RVA 0x2d025c0
OStream& operator<<(OStream& stream, const GameCore::Map::Landmass::Instance& value) {
    stream << CurrentVersion_Map_Landmass;
    stream << value.m_iID;
    stream << value.m_iNumPlots;
    stream << value.m_bWater;
    stream << value.m_kCentroidDelta;
    return stream;
}

// Linux XP2 RVA 0x2d02620
IStream& operator>>(IStream& stream, GameCore::Map::Landmass::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_iID;
    stream >> value.m_iNumPlots;
    stream >> value.m_bWater;
    stream >> value.m_kCentroidDelta;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "au/GameCore/Map/Landmass/Instance.cpp.h"

// Linux XP2 RVA 0x2d027a0
bool GameCore::Map::Landmass::Instance::IsWater() const {
    return m_bWater;
}

namespace GameCore::Map {

} // namespace GameCore::Map

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2d02680
Instance::Instance()
    : m_iID(-1), m_iNumPlots(0), m_bWater(true), m_kCentroidDelta(0, 0), m_kCentroid(-1, -1) {}

// Linux XP2 RVA 0x2d02740
bool Instance::IsLake() const {
    return m_bWater && m_iNumPlots <= Context::Globals::GetParameters()->LAKE_MAX_AREA_SIZE();
}

// Linux XP2 RVA 0x2d02770
void Instance::ChangeCentroid(const PlotCoord& delta) {
    m_kCentroidDelta += delta;
    if (m_iNumPlots > 0) {
        m_kCentroid.x = m_kCentroidDelta.x / m_iNumPlots;
        m_kCentroid.y = m_kCentroidDelta.y / m_iNumPlots;
    }
}

// Linux XP2 RVA 0x2d026d0
void Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_iNumPlots = 0;
    m_bWater = bWater;
    m_kCentroidDelta.x = m_kCentroidDelta.y = 0;
    m_kCentroid.x = m_kCentroid.y = -1;
}

// Linux XP2 RVA 0x2d026f0
void Instance::ChangePlotCount(int iChange) {
    if (!iChange) return;
    IsLake();
    m_iNumPlots += iChange;
    if (m_iNumPlots > 0) {
        m_kCentroid.x = m_kCentroidDelta.x / m_iNumPlots;
        m_kCentroid.y = m_kCentroidDelta.y / m_iNumPlots;
    } else {
        m_kCentroid.x = -1;
        m_kCentroid.y = -1;
    }
}

} // namespace GameCore::Map::Landmass

namespace GameCore::Map::Landmass {

Instance::~Instance() = default;

} // namespace GameCore::Map::Landmass
