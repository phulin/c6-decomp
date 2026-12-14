#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Culture {
public:
    // XP2 declaration 0x2a71590
    ~Culture();
    // XP2 declaration 0x2a718a0
    GameCore::Player::Culture & operator=(const GameCore::Player::Culture & rhs);
    // XP2 declaration 0x2a75ba0
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a75bb0
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2a76420
    const char * GetTypeName(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a76450
    const char * GetTypeName(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2a76480
    const char * GetTypeName(GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2a78050
    bool HasCivicsFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x2a78250
    bool HasCivicsFor(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x2a783c0
    GameCore::CivicTypes FindFeatureModifiedUnlock(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2a79b40
    bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a79ed0
    // DWARF: Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    xp2::Type<"Localization::String"> GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x2a79f20
    // DWARF: int GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const;
    int GetTourismAt(int iPlotIndex, xp2::Type<"Localization::String"> * pkDetailsString) const;
    // XP2 declaration 0x2a7b700
    // DWARF: Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    xp2::Type<"Localization::String"> GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a7bee0
    bool HasGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding, int * pSlot) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Culture>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iModifiedBoost;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>"> m_eCurrentGovernment;  // 0xb8
    xp2::Type<"FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>"> m_ePostAnarchyGovernment;  // 0xd0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iTurnAdopted;  // 0xe8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iAnarchyEndTurn;  // 0x100
    bool m_bGovernmentChangeConsidered;  // 0x118
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abGovernmentUnlocked;  // 0x120
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aiGovernmentUsageCount;  // 0x148
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aLastGovernmentUsed;  // 0x170
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aActivePolicies;  // 0x198
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aPreviousGovernmentPolicies;  // 0x1c0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aModifiedSlots;  // 0x1e8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aModifiedRemovedSlots;  // 0x210
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aReplacedSlots;  // 0x238
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aGovernmentTypeModifiedSlots;  // 0x260
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abPolicyUnlocked;  // 0x288
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abPolicyPurchased;  // 0x2b0
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abPolicyHasBeenEnacted;  // 0x2d8
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abPolicyIsInPlace;  // 0x300
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abPolicyBanned;  // 0x328
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abHasCivic;  // 0x350
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abBoostTriggered;  // 0x378
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_axCulturalProgress;  // 0x3a0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Player::Culture>"> m_uiCivicArraySize;  // 0x3c8
    xp2::Type<"FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture>"> m_kCivicQueue;  // 0x3e0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_xCulturalOverflow;  // 0x428
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_xCultureRateChange;  // 0x440
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Culture>"> m_bCivicCompletedThisTurn;  // 0x458
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture>"> m_eCivicCompletedThisTurn;  // 0x470
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_axTourismOn;  // 0x488
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_abDominantOver;  // 0x4b0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture>"> m_aiTurnsUntilDominant;  // 0x4d8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iTourismModifier;  // 0x500
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_axCachedAllianceTourismBonus;  // 0x518
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_axCachedAllianceCultureBonus;  // 0x530
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iReligiousTourismReduction;  // 0x548
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iOverallTourismReduction;  // 0x560
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_bAlwaysFullReligiousTourism;  // 0x578
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_xLifetimeCulture;  // 0x590
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iStaycationers;  // 0x5a8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iLastTurnStaycationers;  // 0x5c0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iLastTurnTouristsTo;  // 0x5d8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture>"> m_aTouristsFrom;  // 0x5f0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iExtraTradeRouteTourismModifier;  // 0x620
    xp2::Type<"FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture>"> m_eAutoThemedBuilding;  // 0x638
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture>"> m_aTourismLocations;  // 0x650
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture>"> m_aCultureBombTriggers;  // 0x680
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture>"> m_aTourismIntoFavor;  // 0x6b0
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Culture>"> m_bCultureBombConvertsCity;  // 0x6e0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture>"> m_aUnlockFeatures;  // 0x6f8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_xTourismNationalParksModifier;  // 0x728
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture>"> m_aGreatWorkObjectTourismModifiers;  // 0x740
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture>"> m_aPolicyFavorList;  // 0x770
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture>"> m_aBuildingFavorList;  // 0x7a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iTurnLastPolicyChange;  // 0x7d0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iNumRandomCivicBoostsOnNewEra;  // 0x7e8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iFreeCivicBoostWonderEra;  // 0x800
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Culture>"> m_iOtherGovernmentIntoleranceMultiplier;  // 0x818
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iOtherGovernmentIntoleranceModifier;  // 0x830
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iNumCivicsRepeated;  // 0x848
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iAutoThemedBuildingsWithXSlots;  // 0x860
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iAutoThemedWondersWithXSlots;  // 0x878
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iAllGreatWorksTourismModifier;  // 0x890
    xp2::Type<"FAutoVariable<int, GameCore::Player::Culture>"> m_iAllGreatWorksYieldModifier;  // 0x8a8
};

} // namespace xp2::GameCore::Player
