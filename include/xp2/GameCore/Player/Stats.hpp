#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Stats {
public:
    // XP2 declaration 0x2b7f0e0
    ~Stats();
    // XP2 declaration 0x2b80640
    int GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const;
    // XP2 declaration 0x2b82050
    int GetNumWMDsOfType(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2b828b0
    int GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2b839e0
    void LogStats();
private:
    xp2::Type<"const int"> PLAYER_STATS_LOGGING;
    xp2::Type<"const int"> PLAYER_STATS_LOGGING_2;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Stats>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iMaxMeleeStrengthTrained;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iMaxRangedStrengthTrained;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iMaxBombardStrengthTrained;  // 0xc8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iMilitaryStrength;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iAirMilitaryStrength;  // 0xf8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iLandMilitaryStrength;  // 0x110
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iNavalMilitaryStrength;  // 0x128
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iMilitaryStrengthFromGold;  // 0x140
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iBarbariansKilled;  // 0x158
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iBarbarianCampsCleared;  // 0x170
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTilesPillaged;  // 0x188
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iCitiesRevolted;  // 0x1a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iCitiesAnnexed;  // 0x1b8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iWMDCityHits;  // 0x1d0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTotalCitiesLostToDisloyalty;  // 0x1e8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTotalCitiesGainedFromDisloyalty;  // 0x200
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTotalNumberOfAlliancesFormed;  // 0x218
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTotalNumberOfEmergencyAlliancesFormed;  // 0x230
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iGoldSpentLevying;  // 0x248
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iEmergenciesJoined;  // 0x260
    xp2::Type<"FAutoVariable<TrackedValue, GameCore::Player::Stats>"> m_iDiplomaticVictoryPoints;  // 0x278
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTotalGovernorsAppointed;  // 0x2b8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iTotalGovernorAssignments;  // 0x2d0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iLifetimeFavor;  // 0x2e8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iCurrentTurnFavor;  // 0x300
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_iLastTurnFavor;  // 0x318
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Stats>"> m_xScienceVictoryPoints;  // 0x330
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Stats>"> m_xScienceVictoryPointsPerTurn;  // 0x348
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>"> m_aiNumUnitsConstructed;  // 0x360
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>"> m_aiNumProjectsAdvanced;  // 0x390
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>"> m_aiWondersLostPlots;  // 0x3c0
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Stats>"> m_axCachedYields;  // 0x3f0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aRemovedFeatureCounts;  // 0x418
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aNationalParkCounts;  // 0x550
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aPlacedForestCounts;  // 0x688
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aKnownWMDCounts;  // 0x7c0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aClearedBanditCampCounts;  // 0x8f8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aCityStateWarCounts;  // 0xa30
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats>"> m_aPlayersRevived;  // 0xb68
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_FertilityAddedByDroughts;  // 0xca0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_TilesDamagedByDroughts;  // 0xcb8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_PopulationLostByDroughts;  // 0xcd0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_UnitsKilledByDroughts;  // 0xce8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_FertilityAddedByFloods;  // 0xd00
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_TilesDamagedByFloods;  // 0xd18
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_PopulationLostByFloods;  // 0xd30
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_UnitsKilledByFloods;  // 0xd48
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_FertilityAddedByStorms;  // 0xd60
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_TilesDamagedByStorms;  // 0xd78
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_PopulationLostByStorms;  // 0xd90
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_UnitsKilledByStorms;  // 0xda8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_FertilityAddedByVolcanos;  // 0xdc0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_TilesDamagedByVolcanos;  // 0xdd8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_PopulationLostByVolcanos;  // 0xdf0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Stats>"> m_UnitsKilledByVolcanos;  // 0xe08
    const GameCore::Player::Instance * m_pPlayer;  // 0xe20
    xp2::Type<"GameCore::Message::Handle"> m_onCityTransferred;  // 0xe28
    xp2::Type<"GameCore::Message::Handle"> m_OnRandomEventDamageEventHandle;  // 0xe38
};

} // namespace xp2::GameCore::Player
