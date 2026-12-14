#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Religion {
public:
    // XP2 declaration 0x2b5e670
    ~Religion();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Religion>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    GameCore::Game::Religion * m_pGameReligion;  // 0xa0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Religion>"> m_xFaithBalance;  // 0xa8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Religion>"> m_xFaithRateChange;  // 0xc0
    xp2::Type<"FAutoVariable<GameCore::BeliefTypes, GameCore::Player::Religion>"> m_ePantheonType;  // 0xd8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iNumBeliefsEarned;  // 0xf0
    xp2::Type<"FAutoVariable<GameCore::GreatPersonIndividualTypes, GameCore::Player::Religion>"> m_eGreatPersonFounder;  // 0x108
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::Player::Religion>"> m_kHolyCityCoord;  // 0x120
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::BeliefYield, eastl::allocator>, GameCore::Player::Religion>"> m_BeliefYields;  // 0x138
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::ReligionBuildingYieldModifier, eastl::allocator>, GameCore::Player::Religion>"> m_BuildingYieldModifiers;  // 0x168
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iReligionBuildingDiscount;  // 0x198
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iSpreadDistance;  // 0x1b0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iCombatLoss;  // 0x1c8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_bInquisition;  // 0x1e0
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Religion>"> m_bGainsAllFollowerBeliefs;  // 0x1f8
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Religion>"> m_bFounderBeliefOfMajorityReligion;  // 0x210
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iFaithPerPeacefulReligionFounder;  // 0x228
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iSpreadMultiplier;  // 0x240
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::Player::Religion>"> m_eSpreadEnhancingTech;  // 0x258
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iTechEnabledSpreadMultiplier;  // 0x270
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iNaturalWonderRelic;  // 0x288
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iFaithFromDispersal;  // 0x2a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iReligiousPressurePerGreatPersonActivated;  // 0x2b8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_aiEnableWallAttackWholeGameSameReligion;  // 0x2d0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Religion>"> m_aiEnableWallAttackWholeGameSameReligionPromotionClass;  // 0x2e8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iStartInquisitionCharges;  // 0x310
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iSpreadTradeRoutePressureDestinationModifier;  // 0x328
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iSpreadTradeRoutePressureOriginModifier;  // 0x340
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iAddFaithHarvestModifier;  // 0x358
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iAddFaithChopModifier;  // 0x370
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_iAddFaithBarbarianPlunderModifier;  // 0x388
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_bAdoptsAllyFoundedReligions;  // 0x3a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_bTreatAllyCapitalAsHolyCity;  // 0x3b8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Religion>"> m_bTreatHolySitesAsHolyCity;  // 0x3d0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Religion>"> m_aUnitsReligionStrengthByReligion;  // 0x3e8
    xp2::Type<"GameCore::Message::Handle"> m_kGreatPersonActivatedHandle;  // 0x410
};

} // namespace xp2::GameCore::Player
