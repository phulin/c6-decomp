#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class Eras {
public:
    class Values;
    // XP2 declaration 0x274a200
    Eras();
    // XP2 declaration 0x274a210
    ~Eras();
    // XP2 declaration 0x274a220
    void Initialize(const GameCore::Game::Eras * pkEras, bool bInitializeChildObjects);
    // XP2 declaration 0x274a230
    // DWARF: static void Fill(const GameCore::Game::Eras * pkEras, GameCore::Cache::Game::Eras::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::Eras * pkEras, xp2::Type<"GameCore::Cache::Game::Eras::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x274aad0
    void Uninitialize();
    // XP2 declaration 0x274aae0
    void Update(const GameCore::Game::Eras * pkEras, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x274ab10
    // DWARF: static void Check(const GameCore::Game::Eras * pkEras, const GameCore::Cache::Game::Eras::Values & kValues);
    static void Check(const GameCore::Game::Eras * pkEras, const xp2::Type<"GameCore::Cache::Game::Eras::Values"> & kValues);
    // XP2 declaration 0x274ab70
    void Update(const GameCore::Cache::GameEras::EventStream::Entry & kEventEntry);
    // XP2 declaration 0x274ab80
    GameCore::EraTypes GetCurrentEra() const;
    // XP2 declaration 0x274ab90
    int GetCurrentEraStartTurn() const;
    // XP2 declaration 0x274aba0
    int GetCurrentEraMinimumEndTurn() const;
    // XP2 declaration 0x274abb0
    int GetCurrentEraMaximumEndTurn() const;
    // XP2 declaration 0x274abc0
    int GetCurrentEraNumPlayersMoreAdvanced() const;
    // XP2 declaration 0x274abd0
    int GetCurrentEraNumPlayersAsOrLessAdvanced() const;
    // XP2 declaration 0x274abe0
    int GetNextEraCountdown() const;
    // XP2 declaration 0x274abf0
    bool HasGoldenAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274ac30
    bool HasHeroicGoldenAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274ac70
    bool HasDarkAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274acb0
    // DWARF: void GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> & vChoices) const;
    void GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<GameCore::CommemorationTypes, eastl::allocator>"> & vChoices) const;
    // XP2 declaration 0x274ad00
    // DWARF: void GetPlayerComplimentChoices(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vChoices) const;
    void GetPlayerComplimentChoices(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<int, eastl::allocator>"> & vChoices) const;
    // XP2 declaration 0x274ad50
    int GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274adc0
    int GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274ae30
    // DWARF: void GetPlayerCurrentEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const;
    void GetPlayerCurrentEraScores(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<int, eastl::allocator>"> & vScores) const;
    // XP2 declaration 0x274ae80
    int GetPlayerCurrentEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274aec0
    int GetPlayerCurrentEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274af00
    int GetPlayerCurrentEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274af40
    int GetPlayerCurrentEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274af80
    int GetPlayerCurrentEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274afc0
    int GetPlayerCurrentEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b000
    int GetPlayerCurrentEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b040
    int GetPlayerCurrentEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b080
    int GetPlayerCurrentEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b0c0
    int GetPlayerCurrentEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b100
    int GetPlayerCurrentEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b140
    int GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b180
    int GetPlayerCurrentEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b1c0
    int GetPlayerCurrentEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b200
    int GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b240
    int GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b280
    int GetPlayerCurrentEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b2c0
    int GetPlayerCurrentEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b300
    int GetPlayerCurrentEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b340
    int GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b380
    int GetPlayerCurrentEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b3c0
    // DWARF: void GetPlayerPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const;
    void GetPlayerPreviousEraScores(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<int, eastl::allocator>"> & vScores) const;
    // XP2 declaration 0x274b410
    int GetPlayerPreviousEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b450
    int GetPlayerPreviousEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b490
    int GetPlayerPreviousEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b4d0
    int GetPlayerPreviousEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b510
    int GetPlayerPreviousEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b550
    int GetPlayerPreviousEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b590
    int GetPlayerPreviousEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b5d0
    int GetPlayerPreviousEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b610
    int GetPlayerPreviousEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b650
    int GetPlayerPreviousEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b690
    int GetPlayerPreviousEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b6d0
    int GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b710
    int GetPlayerPreviousEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b750
    int GetPlayerPreviousEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b790
    int GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b7d0
    int GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b810
    int GetPlayerPreviousEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b850
    int GetPlayerPreviousEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b890
    int GetPlayerPreviousEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b8d0
    int GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b910
    int GetPlayerPreviousEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274b950
    // DWARF: void GetPlayerPreviousPreviousEraScores(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vScores) const;
    void GetPlayerPreviousPreviousEraScores(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<int, eastl::allocator>"> & vScores) const;
    // XP2 declaration 0x274b9a0
    // DWARF: void GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> & vCommemorations) const;
    void GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<GameCore::CommemorationTypes, eastl::allocator>"> & vCommemorations) const;
    // XP2 declaration 0x274b9f0
    int GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274ba30
    int GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274ba70
    int GetPlayerGoldenAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274bab0
    int GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274baf0
    int GetPlayerDarkAgeBaseThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274bb30
    int GetPlayerThresholdBaseline(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274bb70
    // DWARF: void GetPlayerThresholdShifts(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vShifts) const;
    void GetPlayerThresholdShifts(GameCore::PlayerTypes ePlayer, xp2::Type<"eastl::vector<int, eastl::allocator>"> & vShifts) const;
    // XP2 declaration 0x274bbc0
    int GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274bc00
    int GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274bc40
    bool IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x274bc80
    GameCore::EraTypes GetFinalEra() const;
private:
    xp2::Type<"GameCore::Cache::Game::Eras::Values"> m_kValues;  // 0x0
};

class Eras::Values {
public:
    // XP2 declaration 0x274a1f0
    bool operator==(const Eras::Values & rhs) const;
    // XP2 declaration 0x274c210
    Values();
    // XP2 declaration 0x274c220
    ~Values();
    // XP2 declaration 0x274c230
    Eras::Values & operator=(const Eras::Values &);
private:
    xp2::Type<"GameCore::GameEras::Reflection::Variants1"> m_kVariants;  // 0x0
};

} // namespace xp2::GameCore::Cache::Game
