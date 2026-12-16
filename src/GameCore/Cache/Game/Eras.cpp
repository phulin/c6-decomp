#include "GameCore/Cache/Game/Eras.hpp"

#include "GameCore/Cache/GameEras/EventStream/Entry.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"

namespace GameCore::Cache::Game {
namespace {
namespace Reflection = GameCore::GameEras::Reflection;

template<class T>
const T* player_row(const std::array<T, 64>& rows, PlayerTypes player) {
    const auto index = static_cast<unsigned>(player);
    return index < rows.size() ? &rows[index] : nullptr;
}

template<class T>
int player_value(const std::array<T, 64>& rows, PlayerTypes player, int T::*member, int fallback = 0) {
    const auto* row = player_row(rows, player);
    return row ? row->*member : fallback;
}

int score_total(const Reflection::PlayerScores1* row) {
    unsigned total = 0;
    if (row)
        for (int score : row->vEraScores) total += static_cast<unsigned>(score);
    return static_cast<int>(total);
}

void fill_scores(std::array<Reflection::PlayerScores1, 64>& rows,
                 const eastl::vector<GameCore::Game::Eras::PlayerScores>& scores, bool current) {
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Reflection::PlayerScores1 row{};
        if (i < scores.size()) {
            const auto& source = scores[i];
            row.vEraScores = source.vEraScores;
            row.iEraScorePerTechBoost = source.iEraScorePerTechBoost;
            row.iEraScorePerCivicBoost = source.iEraScorePerCivicBoost;
            row.iEraScorePerCurrentTech = source.iEraScorePerCurrentTech;
            row.iEraScorePerCurrentCivic = source.iEraScorePerCurrentCivic;
            row.iEraScorePerCityReligionConversion = source.iEraScorePerCityReligionConversion;
            row.iEraScorePerDistrictConstructed = source.iEraScorePerDistrictConstructed;
            // The reflection record skips the ordinary non-barbarian kill modifier.
            row.iEraScorePerCorpsKilled = source.iEraScorePerCorpsKilled;
            row.iEraScorePerArmyKilled = source.iEraScorePerArmyKilled;
            row.iEraScorePerTradeRouteCompleted = source.iEraScorePerTradeRouteCompleted;
            row.iEraScorePerContinentDiscovered = source.iEraScorePerContinentDiscovered;
            row.iEraScorePerNaturalWonderDiscovered = source.iEraScorePerNaturalWonderDiscovered;
            row.iEraScorePerNonBarbarianUnitSeaKilled = source.iEraScorePerNonBarbarianUnitSeaKilled;
            row.iEraScorePerScienceBuildingConstructed = source.iEraScorePerScienceBuildingConstructed;
            row.iEraScorePerCultureBuildingConstructed = source.iEraScorePerCultureBuildingConstructed;
            // Only the current snapshot reads science again for aerodromes (0x274a49b).
            row.iEraScorePerAerodromeBuildingConstructed = current
                ? source.iEraScorePerScienceBuildingConstructed : source.iEraScorePerAerodromeBuildingConstructed;
            row.iEraScorePerIndustrialBuildingConstructed = source.iEraScorePerIndustrialBuildingConstructed;
            row.iEraScorePerSpySuccessfulMission = source.iEraScorePerSpySuccessfulMission;
            row.iEraScorePerArtifactExtracted = source.iEraScorePerArtifactExtracted;
            row.iEraScorePerGreatPersonEarned = source.iEraScorePerGreatPersonEarned;
            row.iEraScorePerNonBarbarianUnitKilledByGDR = source.iEraScorePerNonBarbarianUnitKilledByGDR;
            row.iEraScorePerUnitPromotionEarned = source.iEraScorePerUnitPromotionEarned;
        }
        rows[i] = row;
    }
}

void fill_thresholds(std::array<Reflection::PlayerThresholds1, 64>& rows,
                     const eastl::vector<GameCore::Game::Eras::PlayerThresholds>& thresholds) {
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Reflection::PlayerThresholds1 row{};
        if (i < thresholds.size()) {
            const auto& source = thresholds[i];
            row.iGoldenAgeThreshold = source.GetGoldenAgeThreshold();
            row.iDarkAgeThreshold = source.GetDarkAgeThreshold();
            row.iGoldenAgeBaseThreshold = source.iGoldenAgeBaseThreshold;
            row.iDarkAgeBaseThreshold = source.iDarkAgeBaseThreshold;
            row.iBaseline = source.GetBaseline();
            row.vThresholdShifts = source.vThresholdShifts;
        }
        rows[i] = row;
    }
}

} // namespace

// Linux XP2 RVA 0x274a200
Eras::Eras() = default;

// Linux XP2 RVA 0x274a210
Eras::~Eras() = default;

// Linux XP2 RVA 0x274a220
void Eras::Initialize(const GameCore::Game::Eras* pkEras, bool bInitializeChildObjects) {
    Fill(pkEras, m_kValues, false);
}

// Linux XP2 RVA 0x274a230
void Eras::Fill(const GameCore::Game::Eras* pkEras, Values& kValues, bool bUpdateChildObjects) {
    if (!pkEras) return;
    auto& v = kValues.m_kVariants;
    v.m_eCurrentEra = pkEras->GetCurrentEra();
    v.m_iCurrentEraStartTurn = pkEras->GetCurrentEraStartTurn();
    v.m_iCurrentEraMinimumEndTurn = pkEras->GetCurrentEraMinimumEndTurn();
    v.m_iCurrentEraMaximumEndTurn = pkEras->GetCurrentEraMaximumEndTurn();
    v.m_iCurrentEraNumPlayersMoreAdvanced = pkEras->GetCurrentEraNumPlayersMoreAdvanced();
    v.m_iCurrentEraNumPlayersAsOrLessAdvanced = pkEras->GetCurrentEraNumPlayersAsOrLessAdvanced();
    v.m_iNextEraCountdown = pkEras->countdown;

    for (std::size_t i = 0; i < v.m_abCurrentGoldenAges.size(); ++i)
        v.m_abCurrentGoldenAges[i] = i < pkEras->golden.size() && pkEras->golden[i];
    for (std::size_t i = 0; i < v.m_abCurrentHeroicGoldenAges.size(); ++i)
        v.m_abCurrentHeroicGoldenAges[i] = pkEras->HasHeroicGoldenAge(static_cast<int>(i));
    for (std::size_t i = 0; i < v.m_abCurrentDarkAges.size(); ++i)
        v.m_abCurrentDarkAges[i] = i < pkEras->dark.size() && pkEras->dark[i];

    fill_scores(v.m_akCurrentPlayerScores, pkEras->scores.current, true);
    fill_scores(v.m_akPreviousPlayerScores, pkEras->scores.previous, false);
    fill_scores(v.m_akPreviousPreviousPlayerScores, pkEras->older_scores, false);
    for (std::size_t i = 0; i < v.m_akCurrentPlayerChoices.size(); ++i) {
        Reflection::PlayerChoices1 row{};
        if (i < pkEras->choices.size()) {
            const auto& source = pkEras->choices[i];
            row.vCommemorateOptions = source.vCommemorateOptions;
            row.vComplimentOptions = source.vComplimentOptions;
            row.vActiveCommemorations = source.vActiveCommemorations;
            row.iNumAllowedCommemorations = source.iNumAllowedCommemorations;
        }
        v.m_akCurrentPlayerChoices[i] = row;
    }
    fill_thresholds(v.m_akCurrentPlayerThresholds, pkEras->thresholds);
    fill_thresholds(v.m_akPreviousPlayerThresholds, pkEras->previous_thresholds);

    // A short quest counter list leaves the rest of the previous snapshot intact.
    for (std::size_t i = 0; i < v.m_abAlwaysAllowCommemorationQuest.size() && i < pkEras->always_allowed.size(); ++i)
        v.m_abAlwaysAllowCommemorationQuest[i] = pkEras->always_allowed[i] > 0;
    v.m_eFinalEra = EraTypes(pkEras->people.GetLastEra());
}

// Linux XP2 RVA 0x274aad0
void Eras::Uninitialize() {}

// Linux XP2 RVA 0x274aae0
void Eras::Update(const GameCore::Game::Eras* pkEras, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkEras, m_kValues);
    Fill(pkEras, m_kValues, false);
}

// Linux XP2 RVA 0x274ab10
void Eras::Check(const GameCore::Game::Eras* pkEras, const Values& kValues) {
    Values scratch;
    Fill(pkEras, scratch, false);
}

// Linux XP2 RVA 0x274ab70
void Eras::Update(const GameCore::Cache::GameEras::EventStream::Entry& kEventEntry) {
    m_kValues = kEventEntry.m_kValues;
}

// Linux XP2 RVA 0x274ab80
GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_kValues.m_kVariants.m_eCurrentEra;
}

// Linux XP2 RVA 0x274ab90
int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}

// Linux XP2 RVA 0x274aba0
int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}

// Linux XP2 RVA 0x274abb0
int Eras::GetCurrentEraMaximumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMaximumEndTurn;
}

// Linux XP2 RVA 0x274abc0
int Eras::GetCurrentEraNumPlayersMoreAdvanced() const {
    return m_kValues.m_kVariants.m_iCurrentEraNumPlayersMoreAdvanced;
}

// Linux XP2 RVA 0x274abd0
int Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    return m_kValues.m_kVariants.m_iCurrentEraNumPlayersAsOrLessAdvanced;
}

// Linux XP2 RVA 0x274abe0
int Eras::GetNextEraCountdown() const {
    return m_kValues.m_kVariants.m_iNextEraCountdown;
}

// Linux XP2 RVA 0x274abf0
bool Eras::HasGoldenAge(PlayerTypes ePlayer) const {
    const auto* flag = player_row(m_kValues.m_kVariants.m_abCurrentGoldenAges, ePlayer);
    return flag && *flag;
}

// Linux XP2 RVA 0x274ac30
bool Eras::HasHeroicGoldenAge(PlayerTypes ePlayer) const {
    const auto* flag = player_row(m_kValues.m_kVariants.m_abCurrentHeroicGoldenAges, ePlayer);
    return flag && *flag;
}

// Linux XP2 RVA 0x274ac70
bool Eras::HasDarkAge(PlayerTypes ePlayer) const {
    const auto* flag = player_row(m_kValues.m_kVariants.m_abCurrentDarkAges, ePlayer);
    return flag && *flag;
}

// Linux XP2 RVA 0x274acb0
void Eras::GetPlayerCommemorateChoices(PlayerTypes ePlayer, eastl::vector<CommemorationTypes>& vChoices) const {
    vChoices.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akCurrentPlayerChoices, ePlayer))
        vChoices = row->vCommemorateOptions;
}

// Linux XP2 RVA 0x274ad00
void Eras::GetPlayerComplimentChoices(PlayerTypes ePlayer, eastl::vector<int>& vChoices) const {
    vChoices.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akCurrentPlayerChoices, ePlayer))
        vChoices = row->vComplimentOptions;
}

// Linux XP2 RVA 0x274ad50
int Eras::GetPlayerCurrentScore(PlayerTypes ePlayer) const {
    return score_total(player_row(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer));
}

// Linux XP2 RVA 0x274adc0
int Eras::GetPlayerPreviousScore(PlayerTypes ePlayer) const {
    return score_total(player_row(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer));
}

// Linux XP2 RVA 0x274ae30
void Eras::GetPlayerCurrentEraScores(PlayerTypes ePlayer, eastl::vector<int>& vScores) const {
    vScores.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer))
        vScores = row->vEraScores;
}

// Linux XP2 RVA 0x274ae80
int Eras::GetPlayerCurrentEraScorePerTechBoost(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerTechBoost);
}

// Linux XP2 RVA 0x274aec0
int Eras::GetPlayerCurrentEraScorePerCivicBoost(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCivicBoost);
}

// Linux XP2 RVA 0x274af00
int Eras::GetPlayerCurrentEraScorePerCurrentTech(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCurrentTech);
}

// Linux XP2 RVA 0x274af40
int Eras::GetPlayerCurrentEraScorePerCurrentCivic(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCurrentCivic);
}

// Linux XP2 RVA 0x274af80
int Eras::GetPlayerCurrentEraScorePerCityReligionConversion(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCityReligionConversion);
}

// Linux XP2 RVA 0x274afc0
int Eras::GetPlayerCurrentEraScorePerDistrictConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerDistrictConstructed);
}

// Linux XP2 RVA 0x274b000
int Eras::GetPlayerCurrentEraScorePerCorpsKilled(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCorpsKilled);
}

// Linux XP2 RVA 0x274b040
int Eras::GetPlayerCurrentEraScorePerArmyKilled(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerArmyKilled);
}

// Linux XP2 RVA 0x274b080
int Eras::GetPlayerCurrentEraScorePerTradeRouteCompleted(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerTradeRouteCompleted);
}

// Linux XP2 RVA 0x274b0c0
int Eras::GetPlayerCurrentEraScorePerContinentDiscovered(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerContinentDiscovered);
}

// Linux XP2 RVA 0x274b100
int Eras::GetPlayerCurrentEraScorePerNaturalWonderDiscovered(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerNaturalWonderDiscovered);
}

// Linux XP2 RVA 0x274b140
int Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerNonBarbarianUnitSeaKilled);
}

// Linux XP2 RVA 0x274b180
int Eras::GetPlayerCurrentEraScorePerScienceBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerScienceBuildingConstructed);
}

// Linux XP2 RVA 0x274b1c0
int Eras::GetPlayerCurrentEraScorePerCultureBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCultureBuildingConstructed);
}

// Linux XP2 RVA 0x274b200
int Eras::GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerAerodromeBuildingConstructed);
}

// Linux XP2 RVA 0x274b240
int Eras::GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerIndustrialBuildingConstructed);
}

// Linux XP2 RVA 0x274b280
int Eras::GetPlayerCurrentEraScorePerSpySuccessfulMission(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerSpySuccessfulMission);
}

// Linux XP2 RVA 0x274b2c0
int Eras::GetPlayerCurrentEraScorePerArtifactExtracted(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerArtifactExtracted);
}

// Linux XP2 RVA 0x274b300
int Eras::GetPlayerCurrentEraScorePerGreatPersonEarned(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerGreatPersonEarned);
}

// Linux XP2 RVA 0x274b340
int Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerNonBarbarianUnitKilledByGDR);
}

// Linux XP2 RVA 0x274b380
int Eras::GetPlayerCurrentEraScorePerUnitPromotionEarned(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerUnitPromotionEarned);
}

// Linux XP2 RVA 0x274b3c0
void Eras::GetPlayerPreviousEraScores(PlayerTypes ePlayer, eastl::vector<int>& vScores) const {
    vScores.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer))
        vScores = row->vEraScores;
}

// Linux XP2 RVA 0x274b410
int Eras::GetPlayerPreviousEraScorePerTechBoost(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerTechBoost);
}

// Linux XP2 RVA 0x274b450
int Eras::GetPlayerPreviousEraScorePerCivicBoost(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCivicBoost);
}

// Linux XP2 RVA 0x274b490
int Eras::GetPlayerPreviousEraScorePerCurrentTech(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCurrentTech);
}

// Linux XP2 RVA 0x274b4d0
int Eras::GetPlayerPreviousEraScorePerCurrentCivic(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCurrentCivic);
}

// Linux XP2 RVA 0x274b510
int Eras::GetPlayerPreviousEraScorePerCityReligionConversion(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCityReligionConversion);
}

// Linux XP2 RVA 0x274b550
int Eras::GetPlayerPreviousEraScorePerDistrictConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerDistrictConstructed);
}

// Linux XP2 RVA 0x274b590
int Eras::GetPlayerPreviousEraScorePerCorpsKilled(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCorpsKilled);
}

// Linux XP2 RVA 0x274b5d0
int Eras::GetPlayerPreviousEraScorePerArmyKilled(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerArmyKilled);
}

// Linux XP2 RVA 0x274b610
int Eras::GetPlayerPreviousEraScorePerTradeRouteCompleted(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerTradeRouteCompleted);
}

// Linux XP2 RVA 0x274b650
int Eras::GetPlayerPreviousEraScorePerContinentDiscovered(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerContinentDiscovered);
}

// Linux XP2 RVA 0x274b690
int Eras::GetPlayerPreviousEraScorePerNaturalWonderDiscovered(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerNaturalWonderDiscovered);
}

// Linux XP2 RVA 0x274b6d0
int Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerNonBarbarianUnitSeaKilled);
}

// Linux XP2 RVA 0x274b710
int Eras::GetPlayerPreviousEraScorePerScienceBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerScienceBuildingConstructed);
}

// Linux XP2 RVA 0x274b750
int Eras::GetPlayerPreviousEraScorePerCultureBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerCultureBuildingConstructed);
}

// Linux XP2 RVA 0x274b790
int Eras::GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerAerodromeBuildingConstructed);
}

// Linux XP2 RVA 0x274b7d0
int Eras::GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerIndustrialBuildingConstructed);
}

// Linux XP2 RVA 0x274b810
int Eras::GetPlayerPreviousEraScorePerSpySuccessfulMission(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerSpySuccessfulMission);
}

// Linux XP2 RVA 0x274b850
int Eras::GetPlayerPreviousEraScorePerArtifactExtracted(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerArtifactExtracted);
}

// Linux XP2 RVA 0x274b890
int Eras::GetPlayerPreviousEraScorePerGreatPersonEarned(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerGreatPersonEarned);
}

// Linux XP2 RVA 0x274b8d0
int Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerNonBarbarianUnitKilledByGDR);
}

// Linux XP2 RVA 0x274b910
int Eras::GetPlayerPreviousEraScorePerUnitPromotionEarned(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerScores, ePlayer,
                        &Reflection::PlayerScores1::iEraScorePerUnitPromotionEarned);
}

// Linux XP2 RVA 0x274b950
void Eras::GetPlayerPreviousPreviousEraScores(PlayerTypes ePlayer, eastl::vector<int>& vScores) const {
    vScores.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akPreviousPreviousPlayerScores, ePlayer))
        vScores = row->vEraScores;
}

// Linux XP2 RVA 0x274b9a0
void Eras::GetPlayerActiveCommemorations(PlayerTypes ePlayer, eastl::vector<CommemorationTypes>& vCommemorations) const {
    vCommemorations.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akCurrentPlayerChoices, ePlayer))
        vCommemorations = row->vActiveCommemorations;
}

// Linux XP2 RVA 0x274b9f0
int Eras::GetPlayerNumAllowedCommemorations(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerChoices, ePlayer,
                        &Reflection::PlayerChoices1::iNumAllowedCommemorations);
}

// Linux XP2 RVA 0x274ba30
int Eras::GetPlayerGoldenAgeThreshold(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iGoldenAgeThreshold, 10);
}

// Linux XP2 RVA 0x274ba70
int Eras::GetPlayerGoldenAgeBaseThreshold(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iGoldenAgeBaseThreshold, 10);
}

// Linux XP2 RVA 0x274bab0
int Eras::GetPlayerDarkAgeThreshold(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iDarkAgeThreshold);
}

// Linux XP2 RVA 0x274baf0
int Eras::GetPlayerDarkAgeBaseThreshold(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iDarkAgeBaseThreshold);
}

// Linux XP2 RVA 0x274bb30
int Eras::GetPlayerThresholdBaseline(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akCurrentPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iBaseline);
}

// Linux XP2 RVA 0x274bb70
void Eras::GetPlayerThresholdShifts(PlayerTypes ePlayer, eastl::vector<int>& vShifts) const {
    vShifts.clear();
    if (const auto* row = player_row(m_kValues.m_kVariants.m_akCurrentPlayerThresholds, ePlayer))
        vShifts = row->vThresholdShifts;
}

// Linux XP2 RVA 0x274bbc0
int Eras::GetPlayerPreviousGoldenAgeThreshold(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iGoldenAgeThreshold, 10);
}

// Linux XP2 RVA 0x274bc00
int Eras::GetPlayerPreviousDarkAgeThreshold(PlayerTypes ePlayer) const {
    return player_value(m_kValues.m_kVariants.m_akPreviousPlayerThresholds, ePlayer,
                        &Reflection::PlayerThresholds1::iDarkAgeThreshold);
}

// Linux XP2 RVA 0x274bc40
bool Eras::IsPlayerAlwaysAllowedCommemorationQuest(PlayerTypes ePlayer) const {
    const auto* flag = player_row(m_kValues.m_kVariants.m_abAlwaysAllowCommemorationQuest, ePlayer);
    return flag && *flag;
}

// Linux XP2 RVA 0x274bc80
GameCore::EraTypes Eras::GetFinalEra() const {
    return m_kValues.m_kVariants.m_eFinalEra;
}

// Linux XP2 RVA 0x274a1f0
bool Eras::Values::operator==(const Eras::Values& rhs) const = default;

} // namespace GameCore::Cache::Game
