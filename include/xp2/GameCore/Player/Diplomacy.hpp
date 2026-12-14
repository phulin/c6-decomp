#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Diplomacy {
public:
    // XP2 declaration 0x2aa0a90
    ~Diplomacy();
    // XP2 declaration 0x2aa7920
    void NeverMakePeaceWith(GameCore::PlayerTypes eRecipient);
    // XP2 declaration 0x2aaec30
    GameCore::AI::DiplomaticStates GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Diplomacy>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilityTypes, 64, 1, 0> >, GameCore::Player::Diplomacy>"> m_diplomaticVisibility;  // 0xa0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilitySources, Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilitySources, 64, 1, 0> >, GameCore::Player::Diplomacy>"> m_visibilitySource;  // 0x1d8
    xp2::Type<"FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>"> m_GossipReportMap;  // 0x310
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>, GameCore::Player::Instance>"> m_aDynamicBonuses;  // 0x350
    xp2::Type<"FAutoVariable<Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy>"> m_bHadFriendlyMeeting;  // 0x380
    xp2::Type<"FAutoVariable<Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy>"> m_bHasDelegation;  // 0x3d0
    xp2::Type<"FAutoVariable<Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy>"> m_bHasEmbassy;  // 0x420
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Diplomacy>"> m_bCanEnforceBorders;  // 0x470
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iOpenBordersFromCount;  // 0x488
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iOpenBordersEndedTurn;  // 0x598
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iDenounced;  // 0x6a8
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iCitiesRazed;  // 0x7b8
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iCitiesLiberated;  // 0x8c8
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iTilesCultureBombed;  // 0x9d8
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iNukesUsedAgainstYou;  // 0xae8
    xp2::Type<"FAutoVariable<Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy>"> m_bConvertedCity;  // 0xbf8
    xp2::Type<"FAutoVariable<Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy>"> m_bOccupiesOriginalCity;  // 0xc48
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iOfferedDeal;  // 0xc98
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iWarWeariness;  // 0xda8
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iWarmongerModifier;  // 0xeb8
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::Player::Diplomacy>"> m_iEraPlayerMet;  // 0xfc8
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy>"> m_aYieldPerDelegation;  // 0x10d8
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy>"> m_aYieldPerEmbassy;  // 0x1108
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iEnemyWarWearinessMultiplier;  // 0x1138
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iDomesticWarWearinessMultiplier;  // 0x1150
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iOverallWarWearinessMultiplier;  // 0x1168
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iJointWarExperienceRange;  // 0x1180
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iJointWarPlunderMultiplier;  // 0x1198
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iAlliedWarWarmongerDiscount;  // 0x11b0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iMaxWarmongerPercent;  // 0x11c8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iAlliancePointsForModifier;  // 0x11e0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iAlliancePointsForTradeModifier;  // 0x11f8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iAlliancePointsForCommonEnemyModifier;  // 0x1210
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Diplomacy>"> m_xWarmongerScalingMultiplier;  // 0x1228
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Diplomacy>"> m_bNoOccupationPenalties;  // 0x1240
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Diplomacy>"> m_bAllAlliancesProvideSharedVis;  // 0x1258
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iGrievanceGenerationModifier;  // 0x1270
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iGrievanceDecayModifier;  // 0x1288
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Diplomacy>"> m_bGrievanceDecayDisabled;  // 0x12a0
    xp2::Type<"FAutoVariable<GameCore::Player::DiplomacyBlackboard, GameCore::Player::Diplomacy>"> m_blackboard;  // 0x12b8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::CityWarWeariness, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Diplomacy>"> m_aWarWearinessAllocations;  // 0x1c88
    xp2::Type<"FAutoVariable<Types::StaticArray<GameCore::Player::CasusBelliData, 64>, GameCore::Player::Diplomacy>"> m_aCasusBelliAvailable;  // 0x1cb0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DiplomaticYieldModifier, eastl::allocator>, GameCore::Player::Diplomacy>"> m_aDiplomaticYieldModifiers;  // 0x1f00
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DiplomaticMovementModifier, eastl::allocator>, GameCore::Player::Diplomacy>"> m_aDiplomaticMovementModifiers;  // 0x1f30
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DiplomaticCombatModifier, eastl::allocator>, GameCore::Player::Diplomacy>"> m_aDiplomaticCombatModifiers;  // 0x1f60
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::DiploActionPrereqOverride, eastl::allocator>, GameCore::Player::Diplomacy>"> m_aDiploActionOverrides;  // 0x1f90
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::BannedDiploActionsSpecificCivilizations, eastl::allocator>, GameCore::Player::Diplomacy>"> m_aBannedDiploActionsSpecificCivilizations;  // 0x1fc0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastWarInitiated;  // 0x1ff0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastWarReceived;  // 0x2008
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastCityLiberated;  // 0x2020
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastSurpriseWarInitiated;  // 0x2038
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastLiberationWarInitiated;  // 0x2050
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastProtectorateWarInitiated;  // 0x2068
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastTerritorialWarInitiated;  // 0x2080
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iTurnLastCityCaptured;  // 0x2098
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iNumWarsDeclared;  // 0x20b0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iNumSurpriseWarsDeclared;  // 0x20c8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy>"> m_iAlliancePointsPerPlayer;  // 0x20e0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy>"> m_aiBannedDiploActions;  // 0x2110
    xp2::Type<"FAutoVariable<Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64>, GameCore::Player::Diplomacy>"> m_bAvailableCongressDiscussions;  // 0x2140
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceScienceMultiplier;  // 0x2950
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceTourismMultiplier;  // 0x2968
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceCultureMultiplier;  // 0x2980
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceFaithPerCitizen;  // 0x2998
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceReligiousPressureMultiplier;  // 0x29b0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceEnvoysMultiplier;  // 0x29c8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_AllianceResearchTurns;  // 0x29e0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iFavorPerDelegation;  // 0x29f8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Diplomacy>"> m_iFavorPerEmbassy;  // 0x2a10
    xp2::Type<"GameCore::Message::Handle"> m_playerMetHandle;  // 0x2a28
    xp2::Type<"GameCore::Message::Handle"> m_playerDestroyedHandle;  // 0x2a38
    xp2::Type<"GameCore::Message::Handle"> m_startTradeRouteHandle;  // 0x2a48
    xp2::Type<"GameCore::Message::Handle"> m_endTradeRoutedHandle;  // 0x2a58
    xp2::Type<"GameCore::Message::Handle"> m_techResearchedHandle;  // 0x2a68
    xp2::Type<"GameCore::Message::Handle"> m_civicCulturevatedHandle;  // 0x2a78
    xp2::Type<"GameCore::Message::Handle"> m_playerTurnStartedHandle;  // 0x2a88
    xp2::Type<"GameCore::Message::Handle"> m_cityBuiltHandle;  // 0x2a98
    xp2::Type<"GameCore::Message::Handle"> m_nukeUsedHandle;  // 0x2aa8
    xp2::Type<"GameCore::Message::Handle"> m_cityOccupiedHandle;  // 0x2ab8
    xp2::Type<"GameCore::Message::Handle"> m_lastCityOccupiedHandle;  // 0x2ac8
    xp2::Type<"GameCore::Message::Handle"> m_cityLiberatedHandle;  // 0x2ad8
    xp2::Type<"GameCore::Message::Handle"> m_cityRazedHandle;  // 0x2ae8
    xp2::Type<"GameCore::Message::Handle"> m_cityCededHandle;  // 0x2af8
    xp2::Type<"GameCore::Message::Handle"> m_cityReturnedHandle;  // 0x2b08
    xp2::Type<"GameCore::Message::Handle"> m_playerConnectedHandle;  // 0x2b18
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Player::MessageData, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Diplomacy>"> m_heldMessages;  // 0x2b28
    xp2::Type<"FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>"> m_PromisesMadeMap;  // 0x2b50
    xp2::Type<"FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>"> m_LastPromisesMadeMap;  // 0x2b90
    xp2::Type<"FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1, 0> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>"> m_IncursionsMadeMap;  // 0x2bd0
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Diplomacy>"> m_abUnitsBlockedEntry;  // 0x2c10
};

} // namespace xp2::GameCore::Player
