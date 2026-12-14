#pragma once

#include "XP2/Types.hpp"
#include "GameCore/GameEras/Reflection/Variants1.hpp"

#include <EASTL/vector.h>

namespace GameCore::Cache::Game {

class Eras {
public:
    // Linux XP2 RVA 0x274c210 (implicit default constructor)
    // Linux XP2 RVA 0x274c220 (implicit destructor)
    // Linux XP2 RVA 0x274c230 (implicit copy assignment)
    class Values {
    public:
        bool operator==(const Values& rhs) const;
        GameCore::GameEras::Reflection::Variants1 m_kVariants;  // 0x0
    };

    Eras();
    ~Eras();
    void Initialize(const GameCore::Game::Eras* pkEras, bool bInitializeChildObjects);
    static void Fill(const GameCore::Game::Eras* pkEras, Values& kValues, bool bUpdateChildObjects);
    void Uninitialize();
    void Update(const GameCore::Game::Eras* pkEras, bool bUpdateChildObjects, bool bSyncCheck);
    static void Check(const GameCore::Game::Eras* pkEras, const Values& kValues);
    void Update(const GameCore::Cache::GameEras::EventStream::Entry& kEventEntry);
    GameCore::EraTypes GetCurrentEra() const;
    int GetCurrentEraStartTurn() const;
    int GetCurrentEraMinimumEndTurn() const;
    int GetCurrentEraMaximumEndTurn() const;
    int GetCurrentEraNumPlayersMoreAdvanced() const;
    int GetCurrentEraNumPlayersAsOrLessAdvanced() const;
    int GetNextEraCountdown() const;
    bool HasGoldenAge(GameCore::PlayerTypes ePlayer) const;
    bool HasHeroicGoldenAge(GameCore::PlayerTypes ePlayer) const;
    bool HasDarkAge(GameCore::PlayerTypes ePlayer) const;
    void GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes>& vChoices) const;
    void GetPlayerComplimentChoices(GameCore::PlayerTypes ePlayer, eastl::vector<int>& vChoices) const;
    int GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const;
    void GetPlayerCurrentEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int>& vScores) const;
    int GetPlayerCurrentEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerCurrentEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const;
    void GetPlayerPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int>& vScores) const;
    int GetPlayerPreviousEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const;
    void GetPlayerPreviousPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int>& vScores) const;
    void GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes>& vCommemorations) const;
    int GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerGoldenAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerDarkAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerThresholdBaseline(GameCore::PlayerTypes ePlayer) const;
    void GetPlayerThresholdShifts(GameCore::PlayerTypes ePlayer, eastl::vector<int>& vShifts) const;
    int GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    int GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    bool IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const;
    GameCore::EraTypes GetFinalEra() const;
private:
    Values m_kValues;  // 0x0
};


} // namespace GameCore::Cache::Game
