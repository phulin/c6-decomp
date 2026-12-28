#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/IndexSerializer/Functions.inl"
#include "GameCore/Map/Area/Instance.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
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
