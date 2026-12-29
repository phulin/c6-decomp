#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Eras.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Eras = 30;

// Linux XP2 RVA 0x2993570
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerScores& value) {
    stream << CurrentVersion_Game_Eras;
    stream << value.vEraScores;
    stream << value.iEraScorePerCityReligionConversion;
    stream << value.iEraScorePerTechBoost;
    stream << value.iEraScorePerCivicBoost;
    stream << value.iEraScorePerCurrentTech;
    stream << value.iEraScorePerCurrentCivic;
    stream << value.iEraScorePerDistrictConstructed;
    stream << value.iEraScorePerNonBarbarianUnitKilled;
    stream << value.iEraScorePerCorpsKilled;
    stream << value.iEraScorePerArmyKilled;
    stream << value.iEraScorePerTradeRouteCompleted;
    stream << value.iEraScorePerContinentDiscovered;
    stream << value.iEraScorePerNaturalWonderDiscovered;
    stream << value.iEraScorePerNonBarbarianUnitSeaKilled;
    stream << value.iEraScorePerScienceBuildingConstructed;
    stream << value.iEraScorePerCultureBuildingConstructed;
    stream << value.iEraScorePerAerodromeBuildingConstructed;
    stream << value.iEraScorePerIndustrialBuildingConstructed;
    stream << value.iEraScorePerSpySuccessfulMission;
    stream << value.iEraScorePerArtifactExtracted;
    stream << value.iEraScorePerGreatPersonEarned;
    stream << value.iEraScorePerNonBarbarianUnitKilledByGDR;
    stream << value.iEraScorePerUnitPromotionEarned;
    return stream;
}

// Linux XP2 RVA 0x29936b0
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerScores& value) {
    int version;
    stream >> version;
    stream >> value.vEraScores;
    if (version <= 17) {
        eastl::vector<int> unused;
        stream >> unused;
    }
    ReadVersioned(stream, value.iEraScorePerCityReligionConversion, version, 9, 0);
    ReadVersioned(stream, value.iEraScorePerTechBoost, version, 12, 0);
    ReadVersioned(stream, value.iEraScorePerCivicBoost, version, 12, 0);
    ReadVersioned(stream, value.iEraScorePerCurrentTech, version, 29, 0);
    ReadVersioned(stream, value.iEraScorePerCurrentCivic, version, 29, 0);
    ReadVersioned(stream, value.iEraScorePerDistrictConstructed, version, 13, 0);
    ReadVersioned(stream, value.iEraScorePerNonBarbarianUnitKilled, version, 13, 0);
    ReadVersioned(stream, value.iEraScorePerCorpsKilled, version, 23, 0);
    ReadVersioned(stream, value.iEraScorePerArmyKilled, version, 23, 0);
    ReadVersioned(stream, value.iEraScorePerTradeRouteCompleted, version, 13, 0);
    ReadVersioned(stream, value.iEraScorePerContinentDiscovered, version, 14, 0);
    ReadVersioned(stream, value.iEraScorePerNaturalWonderDiscovered, version, 14, 0);
    ReadVersioned(stream, value.iEraScorePerNonBarbarianUnitSeaKilled, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerScienceBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerCultureBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerAerodromeBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerIndustrialBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerSpySuccessfulMission, version, 21, 0);
    ReadVersioned(stream, value.iEraScorePerArtifactExtracted, version, 21, 0);
    ReadVersioned(stream, value.iEraScorePerGreatPersonEarned, version, 21, 0);
    ReadVersioned(stream, value.iEraScorePerNonBarbarianUnitKilledByGDR, version, 28, 0);
    ReadVersioned(stream, value.iEraScorePerUnitPromotionEarned, version, 30, 0);
    value.vEraScores.resize(22, 0);
    return stream;
}

// Linux XP2 RVA 0x2993ae0
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerChoices& value) {
    stream << CurrentVersion_Game_Eras;
    stream << value.vCommemorateOptions;
    stream << value.vComplimentOptions;
    stream << value.vActiveCommemorations;
    stream << value.iNumAllowedCommemorations;
    return stream;
}

// Linux XP2 RVA 0x2993b40
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerChoices& value) {
    int version;
    stream >> version;
    if (version >= 3 && version < 6) {
        for (int i = 0; i < 3; ++i) {
            int unused;
            stream >> unused;
        }
    }
    ReadVersioned(stream, value.vCommemorateOptions, version, 6, value.vCommemorateOptions);
    ReadVersioned(stream, value.vComplimentOptions, version, 6, value.vComplimentOptions);
    ReadVersioned(stream, value.vActiveCommemorations, version, 10, value.vActiveCommemorations);
    ReadVersioned(stream, value.iNumAllowedCommemorations, version, 10,
                  value.vCommemorateOptions.empty() ? 0 : 1);
    if (version >= 6 && version < 17) value.vCommemorateOptions.clear();
    if (version >= 10 && version < 17) value.vActiveCommemorations.clear();
    return stream;
}

// Linux XP2 RVA 0x2993c70
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerThresholds& value) {
    stream << CurrentVersion_Game_Eras;
    stream << value.iGoldenAgeBaseThreshold;
    stream << value.iDarkAgeBaseThreshold;
    stream << value.iBaseline;
    stream << value.vThresholdShifts;
    return stream;
}

// Linux XP2 RVA 0x2993cd0
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerThresholds& value) {
    int version;
    stream >> version;
    stream >> value.iGoldenAgeBaseThreshold;
    stream >> value.iDarkAgeBaseThreshold;
    ReadVersioned(stream, value.iBaseline, version, 25, 0);
    ReadVersioned(stream, value.vThresholdShifts, version, 18, value.vThresholdShifts);
    value.vThresholdShifts.resize(11, 0);
    return stream;
}

// Linux XP2 RVA 0x2993d70
OStream& operator<<(OStream& stream, const GameCore::Game::Eras& value) {
    stream << CurrentVersion_Game_Eras;
    stream << value.m_eCurrentGameEra;
    stream << value.m_iCurrentEraStartTurn;
    stream << value.m_iNextEraCountdown;
    stream << value.m_bPlayerErasChanged;
    stream << value.m_bStartingThresholdsCalculated;
    stream << value.m_vCurrentGoldenAges;
    stream << value.m_vCurrentDarkAges;
    stream << value.m_vCurrentChoices;
    stream << value.m_vCurrentScores;
    stream << value.m_vPreviousScores;
    stream << value.m_vPreviousPreviousScores;
    stream << value.m_vCurrentThresholds;
    stream << value.m_vSuperGoldenAgeCredits;
    stream << value.m_vAlwaysAllowCommemorationQuestCounts;
    stream << value.m_vExtraEraScorePerPrideMoment;
    stream << value.m_vMinScoreForExtraEraScore;
    stream << value.m_vPreviousThresholds;
    return stream;
}

// Linux XP2 RVA 0x2993ea0
IStream& operator>>(IStream& stream, GameCore::Game::Eras& value) {
    int version;
    stream >> version;
    stream >> value.m_eCurrentGameEra;
    ReadVersioned(stream, value.m_iCurrentEraStartTurn.edit(), version, 19, -1);
    stream >> value.m_iNextEraCountdown;
    stream >> value.m_bPlayerErasChanged;
    ReadVersioned(stream, value.m_bStartingThresholdsCalculated.edit(), version, 27, true);
    stream >> value.m_vCurrentGoldenAges;
    stream >> value.m_vCurrentDarkAges;
    if (version == 2 || version == 3) {
        eastl::vector<int> unused;
        stream >> unused;
    }
    ReadVersioned(stream, value.m_vCurrentChoices.edit(), version, 3,
                  value.m_vCurrentChoices.get());
    ReadVersioned(stream, value.m_vCurrentScores.edit(), version, 4,
                  value.m_vCurrentScores.get());
    ReadVersioned(stream, value.m_vPreviousScores.edit(), version, 5,
                  value.m_vPreviousScores.get());
    ReadVersioned(stream, value.m_vPreviousPreviousScores.edit(), version, 26,
                  value.m_vPreviousPreviousScores.get());
    if (version >= 7 && version <= 9) {
        eastl::vector<int> unused;
        stream >> unused;
    }
    ReadVersioned(stream, value.m_vCurrentThresholds.edit(), version, 8,
                  value.m_vCurrentThresholds.get());
    ReadVersioned(stream, value.m_vSuperGoldenAgeCredits.edit(), version, 11,
                  value.m_vSuperGoldenAgeCredits.get());
    ReadVersioned(stream, value.m_vAlwaysAllowCommemorationQuestCounts.edit(), version, 15,
                  value.m_vAlwaysAllowCommemorationQuestCounts.get());
    ReadVersioned(stream, value.m_vExtraEraScorePerPrideMoment.edit(), version, 16,
                  value.m_vExtraEraScorePerPrideMoment.get());
    ReadVersioned(stream, value.m_vMinScoreForExtraEraScore.edit(), version, 24,
                  value.m_vMinScoreForExtraEraScore.get());
    ReadVersioned(stream, value.m_vPreviousThresholds.edit(), version, 22,
                  value.m_vPreviousThresholds.get());
    return stream;
}

} // namespace Serialization
