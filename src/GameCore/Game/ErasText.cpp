#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Eras.hpp"
#include "au/GameCore/Game/ErasText.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2994840
AutoVariableString Eras::PlayerThresholds::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("iGoldenAgeBaseThreshold = %i, iDarkAgeBaseThreshold = %i",
        iGoldenAgeBaseThreshold, iDarkAgeBaseThreshold);
    text += ", vThresholdShifts = ";
    AutoVariable::toStringVec(text, vThresholdShifts);
    return text;
}

// Linux XP2 RVA 0x29945c0
AutoVariableString Eras::PlayerChoices::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text = AutoVariableString("");
    text += "vCommemorateOptions = ";
    AutoVariable::toStringVec(text, vCommemorateOptions);
    text += ", vComplimentOptions = ";
    AutoVariable::toStringVec(text, vComplimentOptions);
    text += ", vActiveCommemorations = ";
    AutoVariable::toStringVec(text, vActiveCommemorations);
    text.append_sprintf(", iNumAllowedCommemorations = %d", iNumAllowedCommemorations);
    return text;
}

// Linux XP2 RVA 0x29943c0
AutoVariableString Eras::PlayerScores::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text = AutoVariableString("");
    text += "vEraScores = ";
    AutoVariable::toStringVec(text, vEraScores);
    text.append_sprintf(", iEraScorePerCityReligionConversion = %d, iEraScorePerTechBoost = %d, iEraScorePerCivicBoost = %d, iEraScorePerCurrentTech = %d, iEraScorePerCurrentCivic = %d, iEraScorePerDistrictConstructed = %d,  iEraScorePerNonBarbarianUnitKilled = %d, iEraScorePerCorpsKilled = %d, iEraScorePerArmyKilled = %d, iEraScorePerTradeRouteCompleted = %d, iEraScorePerContinentDiscovered = %d, iEraScorePerNaturalWonderDiscovered = %d, iEraScorePerNonBarbarianUnitSeaKilled = %d, iEraScorePerScienceBuildingConstructed = %d, iEraScorePerCultureBuildingConstructed = %d, iEraScorePerAerodromeBuildingConstructed = %d, iEraScorePerIndustrialBuildingConstructed = %d, iEraScorePerSpySuccessfulMission = %d iEraScorePerArtifactExtracted = %d iEraScorePerGreatPersonEarned = %d iEraScorePerNonBarbarianUnitKilledByGDR = %d",
        iEraScorePerCityReligionConversion, iEraScorePerTechBoost, iEraScorePerCivicBoost,
        iEraScorePerCurrentTech, iEraScorePerCurrentCivic, iEraScorePerDistrictConstructed,
        iEraScorePerNonBarbarianUnitKilled, iEraScorePerCorpsKilled, iEraScorePerArmyKilled,
        iEraScorePerTradeRouteCompleted, iEraScorePerContinentDiscovered,
        iEraScorePerNaturalWonderDiscovered, iEraScorePerNonBarbarianUnitSeaKilled,
        iEraScorePerScienceBuildingConstructed, iEraScorePerCultureBuildingConstructed,
        iEraScorePerAerodromeBuildingConstructed, iEraScorePerIndustrialBuildingConstructed,
        iEraScorePerSpySuccessfulMission, iEraScorePerArtifactExtracted,
        iEraScorePerGreatPersonEarned, iEraScorePerNonBarbarianUnitKilledByGDR);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x299adf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerScores & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x299ae40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerChoices & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x299ae90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerThresholds & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
