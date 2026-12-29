#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_Manager = 28;

// Linux XP2 RVA 0x2967140
OStream& operator<<(OStream& saveTo, const GameCore::Game::Climate::Manager& readFrom) {
    saveTo << CurrentVersion_Game_Climate_Manager;
    saveTo << readFrom.GetValues().m_aResourcesExpended;
    saveTo << readFrom.GetValues().m_aCO2ByUsageType;
    saveTo << readFrom.GetValues().m_aCarbonSequestered;
    saveTo << readFrom.GetValues().m_iClimateChangeForLastSeaLevelEvent;
    saveTo << readFrom.GetValues().m_iSeverityForLastSeaLevelEvent;
    saveTo << readFrom.GetValues().m_iTilesFlooded;
    saveTo << readFrom.GetValues().m_iTilesSubmerged;
    saveTo << readFrom.GetValues().m_iTotalForestedTiles;
    saveTo << readFrom.GetValues().m_iTurnFirstResourceConsumed;
    saveTo << readFrom.GetValues().m_iCumulativeDeforestationPoints;
    saveTo << readFrom.GetValues().m_iCO2FootprintModifier;
    saveTo << readFrom.GetValues().m_eDeforestationType;
    saveTo << readFrom.GetValues().m_iNextIceLossTurns;
    saveTo << readFrom.GetValues().m_iNextSeaLevelRiseTurns;
    saveTo << readFrom.GetValues().m_bHaltFloodFertility;
    saveTo << readFrom.GetValues().m_bHaltStormFertility;
    saveTo << readFrom.GetValues().m_iFertilityRemovalChance;
    saveTo << readFrom.GetValues().m_aThisTurnCO2Footprint;
    saveTo << readFrom.GetValues().m_aLastTurnCO2Footprint;
    saveTo << readFrom.GetValues().m_iLastTurnWorstCO2Footprint;
    saveTo << readFrom.GetValues().m_iLastTurnAverageCO2Footprint;
    saveTo << readFrom.GetValues().m_aStorms;
    saveTo << readFrom.GetValues().m_aDroughts;
    saveTo << readFrom.GetValues().m_aOneOffs;
    return saveTo;
}

// Linux XP2 RVA 0x2967380
IStream& operator>>(IStream& loadFrom, GameCore::Game::Climate::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    ReadVersioned(loadFrom, writeTo.EditValues().m_aResourcesExpended, iVersion, 2,
                  writeTo.EditValues().m_aResourcesExpended);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aCO2ByUsageType, iVersion, 22,
                  writeTo.EditValues().m_aCO2ByUsageType);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aCarbonSequestered, iVersion, 8,
                  writeTo.EditValues().m_aCarbonSequestered);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iClimateChangeForLastSeaLevelEvent, iVersion,
                  3, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iSeverityForLastSeaLevelEvent, iVersion, 4, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTilesFlooded, iVersion, 9, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTilesSubmerged, iVersion, 9, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTotalForestedTiles, iVersion, 11, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTurnFirstResourceConsumed, iVersion, 11, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iCumulativeDeforestationPoints, iVersion, 11, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iCO2FootprintModifier, iVersion, 11, 0);
    if (iVersion >= 12) {
        loadFrom >> writeTo.EditValues().m_eDeforestationType;
    } else {
        writeTo.EditValues().m_eDeforestationType =
            static_cast<GameCore::DeforestationTypes>(-1);
    }
    ReadVersioned(loadFrom, writeTo.EditValues().m_iNextIceLossTurns, iVersion, 17, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iNextSeaLevelRiseTurns, iVersion, 17, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_bHaltFloodFertility, iVersion, 20, false);
    ReadVersioned(loadFrom, writeTo.EditValues().m_bHaltStormFertility, iVersion, 20, false);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iFertilityRemovalChance, iVersion, 21, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aThisTurnCO2Footprint, iVersion, 13,
                  writeTo.EditValues().m_aThisTurnCO2Footprint);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aLastTurnCO2Footprint, iVersion, 13,
                  writeTo.EditValues().m_aLastTurnCO2Footprint);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iLastTurnWorstCO2Footprint, iVersion, 18, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iLastTurnAverageCO2Footprint, iVersion, 24, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aStorms, iVersion, 5,
                  writeTo.EditValues().m_aStorms);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aDroughts, iVersion, 15,
                  writeTo.EditValues().m_aDroughts);
    if (iVersion == 25 || iVersion == 26) {
        ReadVersioned(loadFrom, writeTo.EditValues().m_aOneOffs, iVersion, 25,
                      writeTo.EditValues().m_aOneOffs);
    }
    ReadVersioned(loadFrom, writeTo.EditValues().m_aOneOffs, iVersion, 25,
                  writeTo.EditValues().m_aOneOffs);
    writeTo.PostUnserialize();
    return loadFrom;
}

} // namespace Serialization
