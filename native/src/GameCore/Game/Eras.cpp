#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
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
#include "String/BasicT.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2994250
int Eras::PlayerScores::GetTotalScore() const {
    unsigned total = 0;
    for (int score : vEraScores) total += score;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2994790
int Eras::PlayerThresholds::GetGoldenAgeThreshold() const {
    unsigned total = iGoldenAgeBaseThreshold;
    for (int shift : vThresholdShifts) total += shift;
    const int result = static_cast<int>(total);
    return result < 0 ? 0 : result;
}

// Linux XP2 RVA 0x29947e0
int Eras::PlayerThresholds::GetDarkAgeThreshold() const {
    unsigned total = iDarkAgeBaseThreshold;
    for (int shift : vThresholdShifts) total += shift;
    const int result = static_cast<int>(total);
    return result < 0 ? 0 : result;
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
        if (GetCurrentEra() != era && Rules::Era::Get().GetMaxEra(GetCurrentEra(), era) == era)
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
    String::Basic result("");
    String::Basic item("");
    for (int i = 0; i < 22; ++i) {
        item.Format("%d, ", vEraScores[i]);
        result += item;
    }
    item.Format("%d", GetTotalScore());
    result += item;
    return result;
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

namespace Localization {
String Lookup(const char*);
}

template<class T>
Localization::String& operator<<(Localization::String&, T);

namespace GameCore::Game {

// Linux XP2 RVA 0x2996140
void Eras::InitializeLogging() {
    ::String::Basic header("Turn,Era,Player,DarkAge,GoldenAge, Commemoration(s),TotalScore,Pride Moments,Tech Boosts,Civic Boosts,Conversions,Districts,Corps Kills,Army Kills,Unit Kills,Trade Routes,Discoveries,Sea Kills,Science Bldgs,Culture Bldgs,Air Bldgs,Industry Bldgs,Spy MIssions,Artifacts,Grt People");
    Context::Globals::GetLogging()->SetLogFileName(0x40c815e3u, L"DynamicEmpires.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x40c815e3u, true);
}

// Linux XP2 RVA 0x2995540
void Eras::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    Reset();
    SubscribeToSignals();
    InitializeLogging();
    if (const auto* config = Context::Globals::GetConfiguration())
        SetCurrentEra(Types::GetIndex(config->GetStartEra()));
}

// Linux XP2 RVA 0x2999ec0
void Eras::Reset() {
    m_eCurrentGameEra = EraTypes::NO_ERA;
    m_iCurrentEraStartTurn = -1;
    m_iNextEraCountdown = -1;
    m_bPlayerErasChanged = false;
    m_bStartingThresholdsCalculated = false;
    m_vCurrentGoldenAges.edit().clear();
    m_vCurrentGoldenAges.edit().resize(64, false);
    m_vCurrentDarkAges.edit().clear();
    m_vCurrentDarkAges.edit().resize(64, false);
    m_vSuperGoldenAgeCredits.edit().clear();
    m_vSuperGoldenAgeCredits.edit().resize(64, 0);
    m_vAlwaysAllowCommemorationQuestCounts.edit().clear();
    m_vAlwaysAllowCommemorationQuestCounts.edit().resize(64, 0);
    m_vExtraEraScorePerPrideMoment.edit().clear();
    m_vExtraEraScorePerPrideMoment.edit().resize(64, 0);
    m_vMinScoreForExtraEraScore.edit().clear();
    m_vMinScoreForExtraEraScore.edit().resize(64, 1);
    m_vCurrentScores.edit().clear();
    m_vCurrentScores.edit().resize(64, PlayerScores{});
    m_vPreviousScores.edit().clear();
    m_vPreviousScores.edit().resize(64, PlayerScores{});
    m_vPreviousPreviousScores.edit().clear();
    m_vPreviousPreviousScores.edit().resize(64, PlayerScores{});
    m_vCurrentChoices.edit().clear();
    m_vCurrentChoices.edit().resize(64, PlayerChoices{});
    m_vCurrentThresholds.edit().clear();
    m_vCurrentThresholds.edit().resize(64, PlayerThresholds{});
    m_vPreviousThresholds.edit().clear();
    m_vPreviousThresholds.edit().resize(64, PlayerThresholds{});
}

// Linux XP2 RVA 0x2996430
int Eras::GetCurrentEraMinimumEndTurn() const {
    int endTurn = 0;
    if (GetCurrentEraStartTurn() >= 0) {
        const auto* era = Definitions::GetEraDefinitions().At(static_cast<unsigned>(GetCurrentEra()));
        if (era) {
            const auto* xp1 = Definitions::GetEra_XP1Definitions().Find(era->GetEraTypeHash());
            if (xp1 && xp1->GetGameEraMinimumTurns().IsValid()) {
                const int duration = Rules::Economic::Get().AdjustForGameSpeed(xp1->GetGameEraMinimumTurns().Get());
                endTurn = GetCurrentEraStartTurn() + duration;
            }
        }
    }
    return endTurn;
}

// Linux XP2 RVA 0x29964f0
int Eras::GetCurrentEraMaximumEndTurn() const {
    if (!GetParent()) return 0x7fffffff;
    if (GetCurrentEraStartTurn() < 0) return GetParent()->GetGameEndTurn();
    GetParent()->GetCurrentGameTurn();
    GetCurrentEraStartTurn();
    const auto* era = Definitions::GetEraDefinitions().At(static_cast<unsigned>(GetCurrentEra()));
    if (!era) return GetParent()->GetGameEndTurn();
    const auto* xp1 = Definitions::GetEra_XP1Definitions().Find(era->GetEraTypeHash());
    if (!xp1) return GetParent()->GetGameEndTurn();
    if (!xp1->GetGameEraMaximumTurns().IsValid()) return GetParent()->GetGameEndTurn();
    const int duration = Rules::Economic::Get().AdjustForGameSpeed(xp1->GetGameEraMaximumTurns().Get());
    return GetCurrentEraStartTurn() + duration;
}

// Linux XP2 RVA 0x2998b70
void Eras::SendQuestRecordedNotification(PlayerTypes player, Localization::String era, EraScoreTypes score) {
    auto message = Localization::Lookup("LOC_NOTIFICATION_QUEST_RECORDED_MESSAGE");
    auto summary = Localization::Lookup("LOC_NOTIFICATION_QUEST_RECORDED_SUMMARY");
    summary << era;
    Reporting::Notification::Send(player, Reporting::Notification::Type(0xb620cc6au), message, summary,
        Reporting::Value(0xf06a2af2u, static_cast<int>(player)), Reporting::Value(0x876d1a64u, static_cast<int>(score)));
}

// Linux XP2 RVA 0x2996cd0
void Eras::DoTurn() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xf10572beu)) return;
    if (GetCurrentEra() == EraTypes::NO_ERA || !m_bStartingThresholdsCalculated.get()) {
        auto first = GetCurrentEra();
        if (first == EraTypes::NO_ERA) {
            const auto* config = Context::Globals::GetConfiguration();
            first = config ? Types::GetIndex(config->GetStartEra()) : Rules::Era::Get().GetFirstEra();
        }
        if (!m_bStartingThresholdsCalculated.get()) {
            for (auto player : Context::Globals::GetPlayerManager().GetAliveMajorIDs())
                RecalculateThresholdShifts(player, first);
        }
        m_bStartingThresholdsCalculated = true;
        if (GetCurrentEra() == EraTypes::NO_ERA) SetCurrentEra(first);
    }
    if (GetCurrentEra() == Rules::Era::Get().GetLastEra()) return;
    if (m_iNextEraCountdown == -1 && IsReadyForTransition()) {
        m_iNextEraCountdown = Context::Globals::GetParameters()->NEXT_ERA_TURN_COUNTDOWN();
        for (auto player : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (player != PlayerTypes::NO_PLAYER)
                Reporting::Event::Send(Reporting::Event::Type(0xa47d34e3u), static_cast<int>(player), m_iNextEraCountdown.get());
        }
    }
    if (m_iNextEraCountdown.get() < 0 || m_iNextEraCountdown-- > 0) return;
    m_iNextEraCountdown = -1;
    const auto previous = GetCurrentEra();
    const auto next = Rules::Era::Get().GetNextEra(GetCurrentEra());
    if (previous == next) return;
    m_vPreviousPreviousScores = m_vPreviousScores.get();
    m_vPreviousScores = m_vCurrentScores.get();
    m_vPreviousThresholds = m_vCurrentThresholds.get();
    History::MomentList moments;
    History::Manager::Get().FindGlobalTopMoments(GetCurrentEra(), 6, moments);
    LogTopGlobalMoments(GetCurrentEra(), moments);
    for (auto player : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        const int index = static_cast<int>(player);
        if (index < 0 || index >= static_cast<int>(m_vCurrentChoices.get().size())) continue;
        UncommemorateAll(player);
        PlayerChoices choices;
        for (const auto* entry : Definitions::GetCommemorationTypeDefinitions()) {
            const auto type = static_cast<CommemorationTypes>(entry->GetCollectionIndex());
            if (entry->GetMinimumGameEraReference()) {
                const auto minEra = static_cast<EraTypes>(entry->GetMinimumGameEraReference()->GetCollectionIndex());
                if (minEra != next && Rules::Era::Get().GetMaxEra(minEra, next) == minEra) continue;
            }
            if (entry->GetMaximumGameEraReference()) {
                const auto maxEra = static_cast<EraTypes>(entry->GetMaximumGameEraReference()->GetCollectionIndex());
                if (maxEra != next && Rules::Era::Get().GetMaxEra(maxEra, next) == next) continue;
            }
            choices.vCommemorateOptions.push_back(type);
        }
        const auto& options = choices.vCommemorateOptions;
        choices.iNumAllowedCommemorations =
            static_cast<int>(options.size()) < Context::Globals::GetParameters()->COMMEMORATE_BASE_CHOICES_ALLOWED()
                ? static_cast<int>(options.size()) : Context::Globals::GetParameters()->COMMEMORATE_BASE_CHOICES_ALLOWED();
        m_vCurrentChoices.edit()[index] = choices;
        if (Context::Globals::GetPlayer(player).IsHuman()) {
            Reporting::Notification::Send(player, Reporting::Notification::Type(0x403ba153u));
            Reporting::Notification::Send(player, Reporting::Notification::Type(0x23ec7effu));
        }
    }
    if (Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xfbe05539u)) {
        DoGoldenAgesAndDarkAges(previous, next);
        Initializer::InitializePlayerRandomAgendasForEra(next);
    }
    SetCurrentEra(next);
}

} // namespace GameCore::Game
