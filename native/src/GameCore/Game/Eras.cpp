#include "GameCore/Game/Eras.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x29941d0
Eras::PlayerScores::PlayerScores() {
    Reset();
}

// Linux XP2 RVA 0x2994200
void Eras::PlayerScores::Reset() {
    vEraScores.clear();
    vEraScores.resize(22, 0);
    iEraScorePerTechBoost = 0;
    iEraScorePerCivicBoost = 0;
    iEraScorePerCurrentTech = 0;
    iEraScorePerCurrentCivic = 0;
    iEraScorePerCityReligionConversion = 0;
    iEraScorePerDistrictConstructed = 0;
    iEraScorePerNonBarbarianUnitKilled = 0;
    iEraScorePerCorpsKilled = 0;
    iEraScorePerArmyKilled = 0;
    iEraScorePerTradeRouteCompleted = 0;
    iEraScorePerContinentDiscovered = 0;
    iEraScorePerNaturalWonderDiscovered = 0;
    iEraScorePerNonBarbarianUnitSeaKilled = 0;
    iEraScorePerScienceBuildingConstructed = 0;
    iEraScorePerCultureBuildingConstructed = 0;
    iEraScorePerAerodromeBuildingConstructed = 0;
    iEraScorePerIndustrialBuildingConstructed = 0;
    iEraScorePerSpySuccessfulMission = 0;
    iEraScorePerArtifactExtracted = 0;
    iEraScorePerGreatPersonEarned = 0;
    iEraScorePerNonBarbarianUnitKilledByGDR = 0;
    iEraScorePerUnitPromotionEarned = 0;
}

// Linux XP2 RVA 0x2994290
::String::Basic Eras::PlayerScores::GetLogString() const {
    if (vEraScores.size() != 22) return String::Basic("");
    std::string result;
    for (std::size_t i = 0; i < 22; ++i) {
        result += std::to_string(vEraScores[i]);
        result += ", ";
    }
    result += std::to_string(GetTotalScore());
    return String::Basic(result.c_str());
}

// Linux XP2 RVA 0x2994540
Eras::PlayerChoices::PlayerChoices() {
    Reset();
}

// Linux XP2 RVA 0x2994590
void Eras::PlayerChoices::Reset() {
    vCommemorateOptions.clear();
    vComplimentOptions.clear();
    vActiveCommemorations.clear();
    iNumAllowedCommemorations = 0;
}

// Linux XP2 RVA 0x2994830
int Eras::PlayerThresholds::GetBaseline() const {
    return iBaseline;
}

// Linux XP2 RVA 0x29962c0
void Eras::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

} // namespace GameCore::Game
