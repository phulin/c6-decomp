#include "FAutoVariableCopy.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Localization/String.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Stats.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Stats = 27;

// Linux XP2 RVA 0x2b7c710
OStream& operator<<(OStream& stream, const GameCore::Player::Stats& value) {
    stream << CurrentVersion_Player_Stats;
    stream << value.m_iMaxMeleeStrengthTrained;
    stream << value.m_iMaxRangedStrengthTrained;
    stream << value.m_iMaxBombardStrengthTrained;
    stream << value.m_iMilitaryStrength;
    stream << value.m_iMilitaryStrengthFromGold;
    stream << value.m_iAirMilitaryStrength;
    stream << value.m_iLandMilitaryStrength;
    stream << value.m_iNavalMilitaryStrength;
    stream << value.m_iBarbariansKilled;
    stream << value.m_iBarbarianCampsCleared;
    stream << value.m_iTilesPillaged;
    stream << value.m_iWMDCityHits;
    stream << value.m_iCitiesRevolted;
    stream << value.m_iCitiesAnnexed;
    stream << value.m_iTotalCitiesLostToDisloyalty;
    stream << value.m_iTotalCitiesGainedFromDisloyalty;
    stream << value.m_iTotalNumberOfAlliancesFormed;
    stream << value.m_iTotalNumberOfEmergencyAlliancesFormed;
    stream << value.m_iGoldSpentLevying;
    stream << value.m_iEmergenciesJoined;
    stream << value.m_iTotalGovernorsAppointed;
    stream << value.m_iTotalGovernorAssignments;
    stream << value.m_iDiplomaticVictoryPoints;
    stream << value.m_iLastTurnFavor;
    stream << value.m_iCurrentTurnFavor;
    stream << value.m_iLifetimeFavor;
    stream << value.m_xScienceVictoryPoints;
    stream << value.m_xScienceVictoryPointsPerTurn;
    WriteIndexHashArray(stream, &value.m_aiNumUnitsConstructed.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_aiNumProjectsAdvanced.get().front(),
                        GameCore::Definitions::GetProjectDefinitions());
    stream << value.m_aiWondersLostPlots;
    WriteIndexHashArray(stream, &value.m_axCachedYields.get().front(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteArray(stream, value.m_aRemovedFeatureCounts.get().data(), 64);
    WriteArray(stream, value.m_aNationalParkCounts.get().data(), 64);
    WriteArray(stream, value.m_aPlacedForestCounts.get().data(), 64);
    WriteArray(stream, value.m_aKnownWMDCounts.get().data(), 64);
    WriteArray(stream, value.m_aClearedBanditCampCounts.get().data(), 64);
    WriteArray(stream, value.m_aCityStateWarCounts.get().data(), 64);
    WriteArray(stream, value.m_aPlayersRevived.get().data(), 64);
    stream << value.m_FertilityAddedByDroughts;
    stream << value.m_TilesDamagedByDroughts;
    stream << value.m_PopulationLostByDroughts;
    stream << value.m_UnitsKilledByDroughts;
    stream << value.m_FertilityAddedByFloods;
    stream << value.m_TilesDamagedByFloods;
    stream << value.m_PopulationLostByFloods;
    stream << value.m_UnitsKilledByFloods;
    stream << value.m_FertilityAddedByStorms;
    stream << value.m_TilesDamagedByStorms;
    stream << value.m_PopulationLostByStorms;
    stream << value.m_UnitsKilledByStorms;
    stream << value.m_FertilityAddedByVolcanos;
    stream << value.m_TilesDamagedByVolcanos;
    stream << value.m_PopulationLostByVolcanos;
    stream << value.m_UnitsKilledByVolcanos;
    return stream;
}

// Linux XP2 RVA 0x2b7cb00
IStream& operator>>(IStream& stream, GameCore::Player::Stats& value) {
    int version;
    stream >> version;
    value.Reset();
    stream >> value.m_iMaxMeleeStrengthTrained;
    stream >> value.m_iMaxRangedStrengthTrained;
    stream >> value.m_iMaxBombardStrengthTrained;
    stream >> value.m_iMilitaryStrength;
    ReadVersioned(stream, value.m_iMilitaryStrengthFromGold, version, 9, 0);
    ReadVersioned(stream, value.m_iAirMilitaryStrength, version, 8, 0);
    ReadVersioned(stream, value.m_iLandMilitaryStrength, version, 4, 0);
    ReadVersioned(stream, value.m_iNavalMilitaryStrength, version, 4, 0);
    ReadVersioned(stream, value.m_iBarbariansKilled, version, 2, 0);
    ReadVersioned(stream, value.m_iBarbarianCampsCleared, version, 15, 0);
    ReadVersioned(stream, value.m_iTilesPillaged, version, 6, 0);
    ReadVersioned(stream, value.m_iWMDCityHits, version, 5, 0);
    ReadVersioned(stream, value.m_iCitiesRevolted, version, 16, 0);
    ReadVersioned(stream, value.m_iCitiesAnnexed, version, 19, 0);
    ReadVersioned(stream, value.m_iTotalCitiesLostToDisloyalty, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalCitiesGainedFromDisloyalty, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalNumberOfAlliancesFormed, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalNumberOfEmergencyAlliancesFormed, version, 17, 0);
    ReadVersioned(stream, value.m_iGoldSpentLevying, version, 22, 0);
    ReadVersioned(stream, value.m_iEmergenciesJoined, version, 22, 0);
    ReadVersioned(stream, value.m_iTotalGovernorsAppointed, version, 17, 0);
    ReadVersioned(stream, value.m_iTotalGovernorAssignments, version, 17, 0);
    if (version >= 20 && version <= 26) {
        int points;
        stream >> points;
        if (version <= 25) points <<= 1;
        value.m_iDiplomaticVictoryPoints.edit() =
            TrackedValue(true, FixedPointT<8>(points));
    } else {
        ReadVersioned(stream, value.m_iDiplomaticVictoryPoints, version, 27,
                      TrackedValue(true, FixedPointT<8>(0)));
    }
    ReadVersioned(stream, value.m_iLastTurnFavor, version, 23, 0);
    ReadVersioned(stream, value.m_iCurrentTurnFavor, version, 23, 0);
    ReadVersioned(stream, value.m_iLifetimeFavor, version, 25, 0);
    ReadVersioned(stream, value.m_xScienceVictoryPoints, version, 21, 0);
    ReadVersioned(stream, value.m_xScienceVictoryPointsPerTurn, version, 21, 0);
    ReadIndexHashArray(stream, &value.m_aiNumUnitsConstructed.edit().front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArrayVersioned(stream, &value.m_aiNumProjectsAdvanced.edit().front(),
                                GameCore::Definitions::GetProjectDefinitions(), version,
                                3, 0);
    ReadVersioned(stream, value.m_aiWondersLostPlots, version, 18,
                  value.m_aiWondersLostPlots);
    ReadIndexHashArrayVersioned(stream, &value.m_axCachedYields.edit().front(),
                                GameCore::Definitions::GetYieldDefinitions(), version,
                                7, FixedPointT<8>(0));
    value.m_aRemovedFeatureCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aRemovedFeatureCounts.edit(), version, 10,
                  value.m_aRemovedFeatureCounts.get());
    value.m_aNationalParkCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aNationalParkCounts.edit(), version, 10,
                  value.m_aNationalParkCounts.get());
    value.m_aPlacedForestCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aPlacedForestCounts.edit(), version, 11,
                  value.m_aPlacedForestCounts.get());
    value.m_aKnownWMDCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aKnownWMDCounts.edit(), version, 12,
                  value.m_aKnownWMDCounts.get());
    value.m_aClearedBanditCampCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aClearedBanditCampCounts.edit(), version, 13,
                  value.m_aClearedBanditCampCounts.get());
    value.m_aCityStateWarCounts.edit().assign(64, 0);
    ReadVersioned(stream, value.m_aCityStateWarCounts.edit(), version, 14,
                  value.m_aCityStateWarCounts.get());
    ReadVersioned(stream, value.m_aPlayersRevived.edit(), version, 26,
                  value.m_aPlayersRevived.get());
    ReadVersioned(stream, value.m_FertilityAddedByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByDroughts, version, 24, 0);
    ReadVersioned(stream, value.m_FertilityAddedByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByFloods, version, 24, 0);
    ReadVersioned(stream, value.m_FertilityAddedByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByStorms, version, 24, 0);
    ReadVersioned(stream, value.m_FertilityAddedByVolcanos, version, 24, 0);
    ReadVersioned(stream, value.m_TilesDamagedByVolcanos, version, 24, 0);
    ReadVersioned(stream, value.m_PopulationLostByVolcanos, version, 24, 0);
    ReadVersioned(stream, value.m_UnitsKilledByVolcanos, version, 24, 0);
    return stream;
}

} // namespace Serialization
