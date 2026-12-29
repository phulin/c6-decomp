#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Area/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Area_Instance = 2;

// Linux XP2 RVA 0x2d00dc0
OStream& operator<<(OStream& saveTo, const GameCore::Map::Area::Instance& readFrom) {
    saveTo << CurrentVersion_Map_Area_Instance;
    saveTo << readFrom.m_iID;
    saveTo << readFrom.m_iPlotCount;
    saveTo << readFrom.m_iCoastalPlotCount;
    saveTo << readFrom.m_iCoastalHillMtnCount;
    saveTo << readFrom.m_iOwnedPlotCount;
    saveTo << readFrom.m_iRiverEdgeCount;
    saveTo << readFrom.m_iUnitCount;
    saveTo << readFrom.m_iCityCount;
    saveTo << readFrom.m_iTotalPopulation;
    saveTo << readFrom.m_iStartingPlotCount;
    saveTo << readFrom.m_iNaturalWonderCount;
    Serialization::WriteArray(saveTo, readFrom.m_aiUnitsPerPlayer, 64);
    Serialization::WriteArray(saveTo, readFrom.m_aiCitiesPerPlayer, 64);
    Serialization::WriteArray(saveTo, readFrom.m_aiPopulationPerPlayer, 64);
    Serialization::WriteArray(saveTo, readFrom.m_aiFreeSpecialist, 64);
    Serialization::WriteArray(saveTo, readFrom.m_aiRevealedPlotCount, 64);
    for (int i = 0; i < 64; ++i) {
        saveTo << readFrom.m_aaiYieldRateModifier[i];
    }
    Serialization::WriteIndexHashArray(saveTo, &readFrom.m_aiResourceCount.front(),
                                       GameCore::Definitions::GetResourceDefinitions());
    Serialization::WriteIndexHashArray(saveTo, &readFrom.m_aiImprovementCount.front(),
                                       GameCore::Definitions::GetImprovementDefinitions());
    saveTo << readFrom.m_Boundaries.m_iEastEdge;
    saveTo << readFrom.m_Boundaries.m_iNorthEdge;
    saveTo << readFrom.m_Boundaries.m_iSouthEdge;
    saveTo << readFrom.m_Boundaries.m_iWestEdge;
    saveTo << readFrom.m_bWater;
    saveTo << readFrom.m_bMountains;
    saveTo << readFrom.m_bCanyons;
    return saveTo;
}

// Linux XP2 RVA 0x2d00fb0
IStream& operator>>(IStream& loadFrom, GameCore::Map::Area::Instance& writeTo) {
    writeTo.Reset();
    int version;
    loadFrom >> version;
    loadFrom >> writeTo.m_iID;
    loadFrom >> writeTo.m_iPlotCount;
    loadFrom >> writeTo.m_iCoastalPlotCount;
    Serialization::ReadVersioned(loadFrom, writeTo.m_iCoastalHillMtnCount, version, 2, 0);
    loadFrom >> writeTo.m_iOwnedPlotCount;
    loadFrom >> writeTo.m_iRiverEdgeCount;
    loadFrom >> writeTo.m_iUnitCount;
    loadFrom >> writeTo.m_iCityCount;
    loadFrom >> writeTo.m_iTotalPopulation;
    loadFrom >> writeTo.m_iStartingPlotCount;
    loadFrom >> writeTo.m_iNaturalWonderCount;
    Serialization::ReadArray(loadFrom, writeTo.m_aiUnitsPerPlayer, 64);
    Serialization::ReadArray(loadFrom, writeTo.m_aiCitiesPerPlayer, 64);
    Serialization::ReadArray(loadFrom, writeTo.m_aiPopulationPerPlayer, 64);
    Serialization::ReadArray(loadFrom, writeTo.m_aiFreeSpecialist, 64);
    Serialization::ReadArray(loadFrom, writeTo.m_aiRevealedPlotCount, 64);
    for (int i = 0; i < 64; ++i) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            loadFrom, writeTo.m_aaiYieldRateModifier[i], true);
    }
    Serialization::ReadIndexHashArray(loadFrom, &writeTo.m_aiResourceCount.front(),
                                      GameCore::Definitions::GetResourceDefinitions());
    Serialization::ReadIndexHashArray(loadFrom, &writeTo.m_aiImprovementCount.front(),
                                      GameCore::Definitions::GetImprovementDefinitions());
    loadFrom >> writeTo.m_Boundaries.m_iEastEdge;
    loadFrom >> writeTo.m_Boundaries.m_iNorthEdge;
    loadFrom >> writeTo.m_Boundaries.m_iSouthEdge;
    loadFrom >> writeTo.m_Boundaries.m_iWestEdge;
    loadFrom >> writeTo.m_bWater;
    loadFrom >> writeTo.m_bMountains;
    loadFrom >> writeTo.m_bCanyons;
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include <algorithm>
#include <cstring>
#include <numeric>
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "au/GameCore/Map/Area/Instance.cpp.h"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d01470
void Instance::Initialize(uint iID, bool bWater) {
    Reset();
    m_iID = iID;
    m_bWater = bWater;
}

} // namespace GameCore::Map::Area

namespace GameCore::Map {

// Linux XP2 RVA 0x2d01530
void Area::Instance::SetMountains(bool bValue) {
    m_bMountains = bValue;
}

// Linux XP2 RVA 0x2d01540
void Area::Instance::SetCanyons(bool bValue) {
    m_bCanyons = bValue;
}

// Linux XP2 RVA 0x2d014f0
void Area::Instance::ChangePlotCount(int iChange) {
    m_iPlotCount += iChange;
}

// Linux XP2 RVA 0x2d01500
void Area::Instance::ChangeCoastalPlotCount(int iChange) {
    m_iCoastalPlotCount += iChange;
}

// Linux XP2 RVA 0x2d01510
void Area::Instance::ChangeCoastalHillMountainCount(int iChange) {
    m_iCoastalHillMtnCount += iChange;
}

// Linux XP2 RVA 0x2d01520
void Area::Instance::ChangeRiverEdgeCount(int iChange) {
    m_iRiverEdgeCount += iChange;
}

// Linux XP2 RVA 0x2d01550
void Area::Instance::ChangeResourceCount(GameCore::ResourceTypes eResource, int iChange) {
    if (eResource != GameCore::ResourceTypes::NO_RESOURCE)
        m_aiResourceCount[static_cast<uint>(eResource)] += iChange;
}

// Linux XP2 RVA 0x2d015e0
void Area::Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount += iChange;
}

// Linux XP2 RVA 0x2d01570
void Area::Instance::ChangeImprovementCount(GameCore::ImprovementTypes eImprovement, int iChange) {
    if (eImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT)
        m_aiImprovementCount[static_cast<uint>(eImprovement)] += iChange;
}

// Linux XP2 RVA 0x2d015f0
void Area::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d014a0
int Instance::GetTotalResources() const {
    const int * end = m_aiResourceCount.end();
    int total = 0;
    for (const int * value = m_aiResourceCount.begin(); value != end; ++value)
        total += *value;
    return total;
}

// Linux XP2 RVA 0x2d01590
int Instance::GetTotalImprovements() const {
    const int * end = m_aiImprovementCount.end();
    int total = 0;
    for (const int * value = m_aiImprovementCount.begin(); value != end; ++value)
        total += *value;
    return total;
}

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d011d0
void Instance::Reset() {
    m_bWater = false;
    m_bMountains = false;
    m_bCanyons = false;
    auto * const resetFields = &m_iPlotCount;
    auto * const yieldModifiers = m_aaiYieldRateModifier;
    std::memset(resetFields, 0,
                sizeof(m_iPlotCount) * 10 + sizeof(m_aiUnitsPerPlayer) * 4);
    std::for_each(yieldModifiers, yieldModifiers + 64,
                  [](GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<
                      GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>& modifiers) {
                      modifiers.Reset(0);
                  });
    std::fill_n(m_aiRevealedPlotCount, 64, 0);
    m_aiResourceCount.clear();
    m_aiImprovementCount.clear();
    m_Boundaries.m_iNorthEdge = m_Boundaries.m_iSouthEdge = 0;
    m_Boundaries.m_iEastEdge = m_Boundaries.m_iWestEdge = 0;
    if (const auto count = Definitions::GetResourceDefinitions().GetCount()) {
        m_aiResourceCount.clear();
        m_aiResourceCount.resize(count, 0);
    }
    if (const auto count = Definitions::GetImprovementDefinitions().GetCount()) {
        m_aiImprovementCount.clear();
        m_aiImprovementCount.resize(count, 0);
    }
}

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area {
Instance::Instance() = default;
}

namespace GameCore::Map::Area {
Instance::~Instance() = default;
}
