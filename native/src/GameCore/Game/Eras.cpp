#include "GameCore/Game/EraThreshold.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2994250
int Eras::PlayerScores::GetTotalScore() const {
    unsigned total = 0;
    for (int score : vEraScores) total += score;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2994790
int Eras::PlayerThresholds::GetGoldenAgeThreshold() const {
    return ShiftAgeThreshold(iGoldenAgeBaseThreshold, vThresholdShifts);
}

// Linux XP2 RVA 0x29947e0
int Eras::PlayerThresholds::GetDarkAgeThreshold() const {
    return ShiftAgeThreshold(iDarkAgeBaseThreshold, vThresholdShifts);
}

// Linux XP2 RVA 0x29962e0
void Eras::UnsubscribeFromSignals() {
    if (!GetParent()) return;
    m_kOnTechnologyBoostTriggeredHandle.Unsubscribe();
    m_kOnCivicBoostTriggeredHandle.Unsubscribe();
    m_kOnTechnologyResearchedHandle.Unsubscribe();
    m_kOnCivicCulturevatedHandle.Unsubscribe();
    m_kOnCityChangesReligionHandle.Unsubscribe();
    m_kOnDistrictConstructedHandle.Unsubscribe();
    m_kOnCombatOccurredHandle.Unsubscribe();
    m_kOnTradeRouteEndedHandle.Unsubscribe();
    m_kOnFindNewContinentHandle.Unsubscribe();
    m_kOnFindWonderHandle.Unsubscribe();
    m_kOnAchieveMomentHandle.Unsubscribe();
    m_kOnBuildingConstructedHandle.Unsubscribe();
    m_kOnSpyDisruptRocketry.Unsubscribe();
    m_kOnSpyGreatWorkHeist.Unsubscribe();
    m_kOnSpyRecruitPartisans.Unsubscribe();
    m_kOnSpySabotageProduction.Unsubscribe();
    m_kOnSpySiphonFunds.Unsubscribe();
    m_kOnSpyStealTechBoost.Unsubscribe();
    m_kOnSpyFabricateScandal.Unsubscribe();
    m_kOnSpyFomentUnrest.Unsubscribe();
    m_kOnSpyNeutralizeGovernor.Unsubscribe();
    m_kOnSpyBreachDam.Unsubscribe();
    m_kOnArtifactExtracted.Unsubscribe();
    m_kOnGreatPersonCreated.Unsubscribe();
    m_kOnTeamVictorious.Unsubscribe();
    m_kOnPromotionEarned.Unsubscribe();
}

// Linux XP2 RVA 0x2996610
int Eras::GetCurrentEraNumPlayersMoreAdvanced() const {
    if (GetCurrentEra() == EraTypes::NO_ERA) return 0;
    int count = 0;
    for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (!player) continue;
        const auto era = player->GetEra();
        if (era != GetCurrentEra() && Rules::Era::Get().GetMaxEra(GetCurrentEra(), era) == era)
            ++count;
    }
    return count;
}

// Linux XP2 RVA 0x29966c0
int Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    const int alive = Context::Globals::GetPlayerManager().GetAliveMajorsCount();
    return alive - GetCurrentEraNumPlayersMoreAdvanced();
}

// Linux XP2 RVA 0x2996830
void Eras::GetPlayerComplimentChoices(PlayerTypes player, eastl::vector<int>& choices) const {
    choices.clear();
    const int index = static_cast<int>(player);
    if (index == -1 || index >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    choices = m_vCurrentChoices.get()[index].vComplimentOptions;
}

uint Eras::ms_uiComponentIndex = ~0u;
uint Eras::ms_uiComponentID = 0;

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

// Linux XP2 RVA 0x29948b0
const GameCore::Game::Eras & Eras::Get() {
    return *static_cast<const Eras*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29948d0
GameCore::Game::Eras & Eras::Edit() {
    return *static_cast<Eras*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29948f0
void Eras::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2996600
const GameCore::Game::Instance * Eras::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x299aa40
GameCore::Game::Instance * Eras::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x20de3f0
GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_eCurrentGameEra.get();
}

// Linux XP2 RVA 0x274c3c0
int Eras::GetCurrentEraStartTurn() const {
    return m_iCurrentEraStartTurn.get();
}

// Linux XP2 RVA 0x29966f0
bool Eras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    const auto& values = m_vCurrentGoldenAges.get();
    if (index == -1 || index >= static_cast<int>(values.size())) return false;
    return values[index];
}

// Linux XP2 RVA 0x29967a0
bool Eras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    const auto& values = m_vCurrentDarkAges.get();
    if (index == -1 || index >= static_cast<int>(values.size())) return false;
    return values[index];
}

// Linux XP2 RVA 0x29969f0
int Eras::GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    const auto& values = m_vCurrentChoices.get();
    if (index == -1 || index >= static_cast<int>(values.size())) return 0;
    return values[index].iNumAllowedCommemorations;
}

// Linux XP2 RVA 0x2996b70
bool Eras::IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    const auto& values = m_vAlwaysAllowCommemorationQuestCounts.get();
    if (index == -1 || index >= static_cast<int>(values.size())) return false;
    return values[index] > 0;
}

// Linux XP2 RVA 0x2998cd0
void Eras::ChangePlayerEraScorePerTechBoost(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerTechBoost += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998d40
void Eras::ChangePlayerEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCivicBoost += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998db0
void Eras::ChangePlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentTech += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998e20
void Eras::ChangePlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentCivic += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998e90
void Eras::ChangePlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCityReligionConversion += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998f00
void Eras::ChangePlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerDistrictConstructed += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998f70
void Eras::ChangePlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCorpsKilled += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2998fe0
void Eras::ChangePlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerArmyKilled += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x29990c0
void Eras::ChangePlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerTradeRouteCompleted += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999130
void Eras::ChangePlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerContinentDiscovered += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x29991a0
void Eras::ChangePlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerNaturalWonderDiscovered += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999050
void Eras::ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerNonBarbarianUnitSeaKilled += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999210
void Eras::ChangePlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerScienceBuildingConstructed += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999280
void Eras::ChangePlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCultureBuildingConstructed += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x29992f0
void Eras::ChangePlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerAerodromeBuildingConstructed += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999360
void Eras::ChangePlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerIndustrialBuildingConstructed += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x29993d0
void Eras::ChangePlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerSpySuccessfulMission += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999440
void Eras::ChangePlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerArtifactExtracted += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x29994b0
void Eras::ChangePlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerGreatPersonEarned += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999520
void Eras::ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerNonBarbarianUnitKilledByGDR += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999590
void Eras::ChangePlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerUnitPromotionEarned += iAmount;
    Reporting::Event::Send(Reporting::Event::Type(0x788b7534u), index, iAmount);
}

// Linux XP2 RVA 0x2999600
int Eras::GetPlayerEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerTechBoost;
}

// Linux XP2 RVA 0x2999640
int Eras::GetPlayerEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCivicBoost;
}

// Linux XP2 RVA 0x2999680
int Eras::GetPlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentTech;
}

// Linux XP2 RVA 0x29996c0
int Eras::GetPlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentCivic;
}

// Linux XP2 RVA 0x2999700
int Eras::GetPlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCityReligionConversion;
}

// Linux XP2 RVA 0x2999740
int Eras::GetPlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerDistrictConstructed;
}

// Linux XP2 RVA 0x2999780
int Eras::GetPlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCorpsKilled;
}

// Linux XP2 RVA 0x29997c0
int Eras::GetPlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerArmyKilled;
}

// Linux XP2 RVA 0x2999840
int Eras::GetPlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerTradeRouteCompleted;
}

// Linux XP2 RVA 0x2999880
int Eras::GetPlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerContinentDiscovered;
}

// Linux XP2 RVA 0x29998c0
int Eras::GetPlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNaturalWonderDiscovered;
}

// Linux XP2 RVA 0x2999800
int Eras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNonBarbarianUnitSeaKilled;
}

// Linux XP2 RVA 0x2999940
int Eras::GetPlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerScienceBuildingConstructed;
}

// Linux XP2 RVA 0x2999900
int Eras::GetPlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCultureBuildingConstructed;
}

// Linux XP2 RVA 0x2999980
int Eras::GetPlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerAerodromeBuildingConstructed;
}

// Linux XP2 RVA 0x29999c0
int Eras::GetPlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerIndustrialBuildingConstructed;
}

// Linux XP2 RVA 0x2999a00
int Eras::GetPlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerSpySuccessfulMission;
}

// Linux XP2 RVA 0x2999a40
int Eras::GetPlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerArtifactExtracted;
}

// Linux XP2 RVA 0x2999a80
int Eras::GetPlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerGreatPersonEarned;
}

// Linux XP2 RVA 0x2999ac0
int Eras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNonBarbarianUnitKilledByGDR;
}

// Linux XP2 RVA 0x2999b00
int Eras::GetPlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerUnitPromotionEarned;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x21d5c00
int GameCore::Game::Eras::GetThresholdShiftFromGovernment(GameCore::GovernmentTypes) { return 0; }
