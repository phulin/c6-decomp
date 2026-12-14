#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Trade {
public:
    // XP2 declaration 0x2b33cd0
    ~Trade();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Trade>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iOutgoingRouteCapacity;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iNotifiedOutgoingRouteCapacity;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iExtraRouteRange;  // 0xc8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iImprovedRouteLevel;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iImmediateTradingPostCount;  // 0xf8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iExtraLandRangeRefuel;  // 0x110
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iExtraWaterRangeRefuel;  // 0x128
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iFreeTechBoostFirstTradingPostEachCiv;  // 0x140
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iFreeCivicBoostFirstTradingPostEachCiv;  // 0x158
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iTradeRouteCapacityIncreaseOnMeeting;  // 0x170
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iForbidLandRouteDomestic;  // 0x188
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iForbidLandRouteInternational;  // 0x1a0
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade>"> m_vbCivReceivedCivicBoostFirstTradingPost;  // 0x1b8
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade>"> m_vbCivReceivedTechBoostFirstTradingPost;  // 0x1e8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonus;  // 0x218
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusForDomestic;  // 0x248
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusForCityState;  // 0x278
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axPerSpecialtyDistrictYieldBonusForDomestic;  // 0x2a8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axPerSpecialtyDistrictYieldBonusForInternational;  // 0x2d8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusForInternational;  // 0x308
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusForIntercontinentalDomestic;  // 0x338
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusForIntercontinentalInternational;  // 0x368
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusForCulturalDominance;  // 0x398
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axYieldBonusForDistrictsCityState;  // 0x3c8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axOriginYieldForAllyRoute;  // 0x3f8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axDestinationYieldForAllyRoute;  // 0x428
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axOriginYieldForSuzerainRoute;  // 0x458
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axDestinationYieldForSuzerainRoute;  // 0x488
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusToOthers;  // 0x4b8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iTechsCivicsPerYield;  // 0x4e8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axYieldBonusPerTradingPostInForeignCity;  // 0x500
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axYieldBonusPerTradingPostInOwnCity;  // 0x530
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axYieldBonusPerPathTile;  // 0x560
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axYieldBonusPerFollower;  // 0x590
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axInternationalYieldModifier;  // 0x5c0
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axOriginYieldModifier;  // 0x5f0
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade>"> m_axDestinationYieldModifier;  // 0x620
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatYieldBonusPerPlayer;  // 0x650
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatOriginYieldPerImprovementAtDestination;  // 0x680
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatDestinationYieldPerImprovementAtDestination;  // 0x6b0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatInternationalYieldPerImprovementAtOrigin;  // 0x6e0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatOriginYieldPerTerrainForDomestic;  // 0x710
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatDestinationYieldPerTerrainForDomestic;  // 0x740
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatOriginYieldPerTerrainForInternational;  // 0x770
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>"> m_axFlatDestinationYieldPerTerrainForInternational;  // 0x7a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iGainTilesEnRouteRadius;  // 0x7d0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iAnyonePlunderFavor;  // 0x7e8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iAnyoneTradeToFavor;  // 0x800
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iInternationalMajorsTradeDisabledCount;  // 0x818
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iInternationalMinorsTradeDisabledCount;  // 0x830
    xp2::Type<"FAutoVariable<int, GameCore::Player::Trade>"> m_iDomesticTradeDisabledCount;  // 0x848
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x860
};

} // namespace xp2::GameCore::Player
