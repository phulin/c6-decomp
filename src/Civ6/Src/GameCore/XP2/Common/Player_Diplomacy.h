#pragma once

#include <cstddef>
#include <cstdint>
#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>
#include "CivTech/SDKSources/EASTL/EASTL/vector_map.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

using GossipTypeCountList = eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DiploVisibilityAddition {
    int m_iAmount;
    GameCore::DiplomaticVisibilitySources m_eSource;
    GameCore::DiplomaticSourceTypes m_eSourceType;
    // XP2 declaration 0x2ab8c60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct DiploVisibilityAddition; }

namespace GameCore::Player {

using DynamicBonusList = eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Player {

struct CityWarWeariness {
    uint m_cityID;
    int m_iAmenitiesLost;
    // XP2 declaration 0x2ab8cc0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct OldPromiseData_Do_Not_Use {
    int m_TurnMade;
    bool m_bPromiseSkipped;
    bool m_bPromiseBroken;
    // XP2 declaration 0x2ab8af0
    AutoVariableString toString() const;
    // XP2 declaration 0x2abf040
    OldPromiseData_Do_Not_Use();
};

} // namespace GameCore::Player

namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }

namespace GameCore::Player {

using OldPromiseTypeMadeList = eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>;

} // namespace GameCore::Player

namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }

namespace GameCore::Player {

using OldPromisesMade = eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct PromiseData {
    int m_TurnMade;
    bool m_bPromiseSkipped;
    bool m_bPromiseBroken;
    bool m_bPromiseBrokenNotificationSent;
    bool m_bPromiseReportRepeatOffense;
    int m_TurnBroken;
    // XP2 declaration 0x2ab8b40
    AutoVariableString toString() const;
    // XP2 declaration 0x2ab4b70
    PromiseData();
};

} // namespace GameCore::Player

namespace GameCore::Player { struct PromiseData; }

namespace GameCore::Player {

using PromiseTypeMadeList = eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct IncursionData {
    int m_TurnMade;
    // XP2 declaration 0x2ab8ba0
    AutoVariableString toString() const;
    // XP2 declaration 0x2ab80d0
    IncursionData();
};

} // namespace GameCore::Player

namespace GameCore::Player { struct IncursionData; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player {

using IncursionsList = ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player

namespace GameCore::Player { struct IncursionData; }

namespace GameCore::Player {

using IncursionMadeList = eastl::vector_map<GameCore::PromiseTypes, ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct CasusBelliData {
    bool m_bHolyWar;
    bool m_bReconquestWar;
    bool m_bLiberationWar;
    bool m_bProtectorateWar;
    bool m_bColonialWar;
    bool m_bTerritorialWar;
    bool m_bGoldenAgeWar;
    bool m_bRetributionWar;
    bool m_bIdeologicalWar;
    // XP2 declaration 0x2ab8d10
    AutoVariableString toString() const;
    // XP2 declaration 0x2acc2f0
    CasusBelliData();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct MessageData {
    bool m_isKudo;
    GameCore::PlayerTypes m_recipient;
    uint m_messageHash;
    bool m_isHiddenAgenda;
    // XP2 declaration 0x2ab8bf0
    AutoVariableString toString() const;
    // XP2 declaration 0x2abc6d0
    MessageData();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DiplomaticYieldModifier {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    GameCore::YieldTypes m_eYieldType;
    int m_iYieldModifier;
    bool m_bStackWithOtherDiploYieldModifiers;
    // XP2 declaration 0x2ab8da0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct DiplomaticYieldModifier; }

namespace GameCore::Player {

using DiplomaticYieldModifierList = eastl::vector<GameCore::Player::DiplomaticYieldModifier, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DiplomaticMovementModifier {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iExtraMoves;
    // XP2 declaration 0x2ab8e00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DiplomaticCombatModifier {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iCombatBonus;
    bool m_bReligiousOnly;
    // XP2 declaration 0x2ab8e60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DiploActionPrereqOverride {
    GameCore::AI::DiplomaticActions m_eDiploAction;
    GameCore::CivicTypes m_eCivicType;
    GameCore::TechTypes m_eTechType;
    // XP2 declaration 0x2ab8ec0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct BannedDiploActionsSpecificCivilizations {
    GameCore::AI::DiplomaticActions m_eDiploAction;
    GameCore::CivilizationTypes m_eCivilization;
    // XP2 declaration 0x2ab8f20
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct BannedDiploActionsSpecificCivilizations; }

namespace GameCore::Player {

using BannedDiploActionsSpecificCivilizationsList = eastl::vector<GameCore::Player::BannedDiploActionsSpecificCivilizations, eastl::allocator>;

struct PlayerDiploInitParameters {
    bool m_bIsScratch;
    bool m_bSerialization;
    // XP2 declaration 0x2ab4410
    PlayerDiploInitParameters();
};

} // namespace GameCore::Player

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::City { class Religion; }
namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { struct CityWarWeariness; }
namespace GameCore::Player { struct IncursionData; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { struct MessageData; }
namespace GameCore::Player { class NotificationID; }
namespace GameCore::Player { struct PlayerDiploInitParameters; }
namespace GameCore::Player { struct PromiseData; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::Player { class Diplomacy; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Diplomacy &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Diplomacy &);
}

namespace GameCore::Player {

class Diplomacy {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Diplomacy &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Diplomacy &);
    using DiplomacyBoolArray = ::Types::StaticArray<bool, 64>;
public:
    enum class ExpelReason : int { NONE = 0, BORDER_CLOSED = 1, LIBERATION = 2, WAR_DECLARED = 3, PEACE_DECLARED = 4, TRANSFER = 5, CULTURE_FLIP = 6, POLICY_CHANGE = 7, };
private:
    FAutoArchiveClassContainer<GameCore::Player::Diplomacy> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoVariable<::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilityTypes, 64, 1, 0> >, GameCore::Player::Diplomacy> m_diplomaticVisibility;
    FAutoVariable<::Types::Vector<GameCore::DiplomaticVisibilitySources, ::Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilitySources, 64, 1, 0> >, GameCore::Player::Diplomacy> m_visibilitySource;
    FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy> m_GossipReportMap;
    FAutoVariable<eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>, GameCore::Player::Instance> m_aDynamicBonuses;
    FAutoVariable<::Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy> m_bHadFriendlyMeeting;
    FAutoVariable<::Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy> m_bHasDelegation;
    FAutoVariable<::Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy> m_bHasEmbassy;
    FAutoVariable<bool, GameCore::Player::Diplomacy> m_bCanEnforceBorders;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iOpenBordersFromCount;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iOpenBordersEndedTurn;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iDenounced;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iCitiesRazed;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iCitiesLiberated;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iTilesCultureBombed;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iNukesUsedAgainstYou;
    FAutoVariable<::Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy> m_bConvertedCity;
    FAutoVariable<::Types::StaticArray<bool, 64>, GameCore::Player::Diplomacy> m_bOccupiesOriginalCity;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iOfferedDeal;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iWarWeariness;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iWarmongerModifier;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::Player::Diplomacy> m_iEraPlayerMet;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy> m_aYieldPerDelegation;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy> m_aYieldPerEmbassy;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iEnemyWarWearinessMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iDomesticWarWearinessMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iOverallWarWearinessMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iJointWarExperienceRange;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iJointWarPlunderMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iAlliedWarWarmongerDiscount;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iMaxWarmongerPercent;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iAlliancePointsForModifier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iAlliancePointsForTradeModifier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iAlliancePointsForCommonEnemyModifier;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Diplomacy> m_xWarmongerScalingMultiplier;
    FAutoVariable<bool, GameCore::Player::Diplomacy> m_bNoOccupationPenalties;
    FAutoVariable<bool, GameCore::Player::Diplomacy> m_bAllAlliancesProvideSharedVis;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iGrievanceGenerationModifier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iGrievanceDecayModifier;
    FAutoVariable<bool, GameCore::Player::Diplomacy> m_bGrievanceDecayDisabled;
    FAutoVariable<GameCore::Player::DiplomacyBlackboard, GameCore::Player::Diplomacy> m_blackboard;
    FAutoVariable<::Types::Vector<GameCore::Player::CityWarWeariness, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Diplomacy> m_aWarWearinessAllocations;
    FAutoVariable<::Types::StaticArray<GameCore::Player::CasusBelliData, 64>, GameCore::Player::Diplomacy> m_aCasusBelliAvailable;
    FAutoVariable<eastl::vector<GameCore::Player::DiplomaticYieldModifier, eastl::allocator>, GameCore::Player::Diplomacy> m_aDiplomaticYieldModifiers;
    FAutoVariable<eastl::vector<GameCore::Player::DiplomaticMovementModifier, eastl::allocator>, GameCore::Player::Diplomacy> m_aDiplomaticMovementModifiers;
    FAutoVariable<eastl::vector<GameCore::Player::DiplomaticCombatModifier, eastl::allocator>, GameCore::Player::Diplomacy> m_aDiplomaticCombatModifiers;
    FAutoVariable<eastl::vector<GameCore::Player::DiploActionPrereqOverride, eastl::allocator>, GameCore::Player::Diplomacy> m_aDiploActionOverrides;
    FAutoVariable<eastl::vector<GameCore::Player::BannedDiploActionsSpecificCivilizations, eastl::allocator>, GameCore::Player::Diplomacy> m_aBannedDiploActionsSpecificCivilizations;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastWarInitiated;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastWarReceived;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastCityLiberated;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastSurpriseWarInitiated;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastLiberationWarInitiated;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastProtectorateWarInitiated;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastTerritorialWarInitiated;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iTurnLastCityCaptured;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iNumWarsDeclared;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iNumSurpriseWarsDeclared;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy> m_iAlliancePointsPerPlayer;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy> m_aiBannedDiploActions;
    FAutoVariable<::Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64>, GameCore::Player::Diplomacy> m_bAvailableCongressDiscussions;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceScienceMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceTourismMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceCultureMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceFaithPerCitizen;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceReligiousPressureMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceEnvoysMultiplier;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_AllianceResearchTurns;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iFavorPerDelegation;
    FAutoVariable<int, GameCore::Player::Diplomacy> m_iFavorPerEmbassy;
    GameCore::Message::Handle m_playerMetHandle;
    GameCore::Message::Handle m_playerDestroyedHandle;
    GameCore::Message::Handle m_startTradeRouteHandle;
    GameCore::Message::Handle m_endTradeRoutedHandle;
    GameCore::Message::Handle m_techResearchedHandle;
    GameCore::Message::Handle m_civicCulturevatedHandle;
    GameCore::Message::Handle m_playerTurnStartedHandle;
    GameCore::Message::Handle m_cityBuiltHandle;
    GameCore::Message::Handle m_nukeUsedHandle;
    GameCore::Message::Handle m_cityOccupiedHandle;
    GameCore::Message::Handle m_lastCityOccupiedHandle;
    GameCore::Message::Handle m_cityLiberatedHandle;
    GameCore::Message::Handle m_cityRazedHandle;
    GameCore::Message::Handle m_cityCededHandle;
    GameCore::Message::Handle m_cityReturnedHandle;
    GameCore::Message::Handle m_playerConnectedHandle;
    FAutoVariable<::Types::Vector<GameCore::Player::MessageData, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Diplomacy> m_heldMessages;
    FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy> m_PromisesMadeMap;
    FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy> m_LastPromisesMadeMap;
    FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy> m_IncursionsMadeMap;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Diplomacy> m_abUnitsBlockedEntry;
public:
    // XP2 declaration 0x2a9eae0
    Diplomacy();
    // XP2 declaration 0x2aa0a90
    ~Diplomacy();
    // XP2 declaration 0x2aa0ef0
    void Initialize(GameCore::Player::Instance * pPlayer, const GameCore::Player::PlayerDiploInitParameters & kParams);
    // XP2 declaration 0x2aa2b80
    void Uninitialize();
    // XP2 declaration 0x2a9db60
    void Reset(const GameCore::Player::PlayerDiploInitParameters & kParams);
    // XP2 declaration 0x27cf1e0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2ab6e00
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2aa2c70
    void DoTurn();
    // XP2 declaration 0x2aa4bb0
    bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa4c10
    bool IsAtWarWithHumans() const;
    // XP2 declaration 0x2aa4cb0
    bool IsAtWarWithAnyMajorCiv() const;
    // XP2 declaration 0x2aa4d40
    int NumMajorCivWars() const;
    // XP2 declaration 0x2aa4de0
    void DeclareWarOn(GameCore::PlayerTypes eRecipient, GameCore::WarTypes warType, bool overrideChecks, bool assumeDenouncement, bool bIsJointWar);
    // XP2 declaration 0x2aa5c00
    void IndividualDeclareWarOn(GameCore::PlayerTypes eRecipient, GameCore::WarTypes warType, bool isTeamWar, bool bIsJointWar);
    // XP2 declaration 0x2aa6610
    void MakePeaceWith(GameCore::PlayerTypes eRecipient, bool overrideChecks);
    // XP2 declaration 0x2aa67b0
    void IndividualMakePeaceWith(GameCore::PlayerTypes eRecipient, bool isTeamPeace);
    // XP2 declaration 0x2aa6f90
    int GetAtWarChangeTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa5010
    bool CanDeclareWarOn(GameCore::PlayerTypes eRecipient, GameCore::WarTypes warType, bool assumeDenouncement, bool assumeCause, int denounceTurnsNeeded, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2aa6fd0
    bool AreTeamsFriendly(GameCore::PlayerTypes eOtherPayer) const;
    // XP2 declaration 0x2aa6ba0
    bool CanMakePeaceWith(GameCore::PlayerTypes eRecipient, bool ignoreTurnLimit, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2aa7920
    void NeverMakePeaceWith(GameCore::PlayerTypes eRecipient);
    // XP2 declaration 0x2aa7970
    bool IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, bool forcePathUpdate, bool assumeDenouncement, bool assumeCorrectState, ::Data::TypedVariantMap * pkResults, bool checkNotifications) const;
    // XP2 declaration 0x2aa7950
    bool IsDiplomaticActionValidIgnoringNotifications(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, bool forcePathUpdate, bool assumeDenouncement, bool assumeCorrectState, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2aa9390
    bool IsDealItemValid(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2aa8d50
    bool HasPendingNotificationForAction(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer) const;
    // XP2 declaration 0x2aa8e00
    bool HasPendingNotificationForAction(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) const;
    // XP2 declaration 0x2aa9280
    void RemovePendingNotificationsForAction(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2aa9300
    void RemoveOlderPendingNotificationsForAction(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eOtherPlayer, GameCore::Player::NotificationID kNotificationID);
    // XP2 declaration 0x2aaa300
    bool ExpelFromTerritory(GameCore::PlayerTypes territoryOwner, GameCore::Player::Diplomacy::ExpelReason eReason, GameCore::PlotCoord * pkExpelPlot);
    // XP2 declaration 0x2aaa5e0
    bool ExpelForeignUnitsFromTerritory(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2aaa710
    bool ExpelFromTile(GameCore::Player::Diplomacy::ExpelReason eReason, const GameCore::PlotCoord kFromPlot, GameCore::PlotCoord * pkFirstExpelPlot);
    // XP2 declaration 0x2aa9f10
    void SetHasMet(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2aa65a0
    bool HasMet(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaa040
    int GetMetTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaa0b0
    GameCore::EraTypes GetMetEra(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aace80
    int GetNumPlayersMet() const;
    // XP2 declaration 0x2aacf30
    int GetNumMajorsMet() const;
    // XP2 declaration 0x2aacfd0
    int GetNumMinorsMet() const;
    // XP2 declaration 0x2aaa100
    bool HadFriendlyMeeting(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaa120
    void SetHadFriendlyMeeting(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aa86f0
    bool HasDelegationAt(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa61d0
    void SetHasDelegationAt(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aa8710
    bool HasEmbassyAt(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa6270
    void SetHasEmbassyAt(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aa8730
    bool HasOpenBordersFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaa150
    void SetHasOpenBordersFrom(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aaa550
    int GetTurnsSinceOpenBordersEnded(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2166c40
    bool CanEnforceBorders() const;
    // XP2 declaration 0x2aaa920
    void SetCanEnforceBorders(bool bNewValue);
    // XP2 declaration 0x2aaaba0
    bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa7290
    bool HasDenounced(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa7240
    bool HasBeenDenouncedBy(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaabf0
    void SetHasDenounced(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aaae30
    void ResetDenouncement(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2aaae60
    int GetDenouncedTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa7860
    bool HasDeclaredFriendship(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aacdc0
    void SetHasDeclaredFriendship(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aace40
    int GetDeclaredFriendshipTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa78a0
    bool HasAllied(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa78e0
    bool HasPermanentAlliance(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaae80
    void SetHasAllied(GameCore::PlayerTypes ePlayer, GameCore::AllianceTypes eNewValue);
    // XP2 declaration 0x2aaaec0
    void IndividualSetHasAllied(GameCore::PlayerTypes ePlayer, GameCore::AllianceTypes eNewValue);
    // XP2 declaration 0x2aab140
    void RenewAlliance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2aab180
    void SetPermanentAlliance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2aab100
    GameCore::AllianceTypes GetAllianceType(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa8840
    GameCore::PlayerTypes GetPlayerWithAllianceType(GameCore::AllianceTypes eAlliance) const;
    // XP2 declaration 0x2aab1c0
    int GetNumAlliances() const;
    // XP2 declaration 0x2aab250
    int GetAllianceLevelWithPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aab2d0
    int GetAlliancePointsWithPlayer(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2aab310
    void ChangeAlliancePointsWithPlayer(GameCore::PlayerTypes otherPlayer, int xChange);
    // XP2 declaration 0x2aa87c0
    int GetAllianceTurnsUntilEnd(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x24291d0
    void SetAllianceScienceMultiplier(int multiplier);
    // XP2 declaration 0x2aab350
    GameCore::FixedPoint GetScienceMultiplierFromAlliances() const;
    // XP2 declaration 0x2429200
    void SetAllianceTourismMultiplier(int multiplier);
    // XP2 declaration 0x2aab450
    GameCore::FixedPoint GetTourismFromAlliances() const;
    // XP2 declaration 0x2429110
    void SetAllianceCultureMultiplier(int multiplier);
    // XP2 declaration 0x2aab5b0
    GameCore::FixedPoint GetCultureFromAlliances() const;
    // XP2 declaration 0x2429230
    void SetAllianceFaithFromCitizens(int multiplier);
    // XP2 declaration 0x2aab710
    GameCore::FixedPoint GetFaithBonusFromAlliances() const;
    // XP2 declaration 0x2429170
    void SetAllianceReligiousPressureIncrease(int multiplier);
    // XP2 declaration 0x2aab860
    GameCore::FixedPoint GetReligiousPressureIncreaseFromAlliances(const GameCore::City::Religion & rCityReligion) const;
    // XP2 declaration 0x2429140
    void SetAllianceEnvoysIncrease(int multiplier);
    // XP2 declaration 0x2aab950
    GameCore::FixedPoint GetEnvoyPointsBonusFromAlliances() const;
    // XP2 declaration 0x24291a0
    void SetAllianceResearchTurns(int turns);
    // XP2 declaration 0x2988100
    int GetAllianceResearchTurns() const;
    // XP2 declaration 0x2428a20
    void ChangeAlliancePointsModifier(int iChange);
    // XP2 declaration 0x29887c0
    int GetAlliancePointsModifier() const;
    // XP2 declaration 0x2428a50
    void ChangeAlliancePointsForTradeModifier(int iChange);
    // XP2 declaration 0x2988790
    int GetAlliancePointsForTradeModifier() const;
    // XP2 declaration 0x24289f0
    void ChangeAlliancePointsForCommonEnemyModifier(int iChange);
    // XP2 declaration 0x29887a0
    int GetAlliancePointsForCommonEnemyModifier() const;
    // XP2 declaration 0x2aa72b0
    bool HasDefensivePact(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aab9e0
    void SetHasDefensivePact(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aaba30
    GameCore::PlayerTypes IsFightingJointWarAgainst(GameCore::PlayerTypes target) const;
    // XP2 declaration 0x2aabb30
    void SetFightingJointWar(GameCore::PlayerTypes target, GameCore::PlayerTypes partner);
    // XP2 declaration 0x2aabb80
    bool IsFightingAnyJointWarWith(GameCore::PlayerTypes partner) const;
    // XP2 declaration 0x2aadee0
    void OnWarDeclared(const GameCore::Player::Instance * declarer, const GameCore::Player::Instance * receiver, GameCore::WarTypes eWarType, bool bIsJointWar);
    // XP2 declaration 0x2aa8780
    GameCore::TechTypes GetResearchAgreementTech(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aabbc0
    void SetResearchAgreementTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x2aabc10
    int ComputeResearchAgreementTurns(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2aabdc0
    void CheckForEarlyResearchAgreementTrigger(GameCore::TechTypes eTech);
    // XP2 declaration 0x2aa73f0
    bool HasCityConvertedBy(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aabe60
    void SetHasCityConvertedBy(GameCore::PlayerTypes ePlayer, bool bNewValue, const GameCore::City::Instance & city);
    // XP2 declaration 0x2aac1a0
    int GetLastTurnOfferedDeal(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aac1c0
    void SetLastTurnOfferedDeal(GameCore::PlayerTypes ePlayer, int iTurn);
    // XP2 declaration 0x2aa7410
    bool IsOccupyingOriginalCity(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aac210
    void SetOccupyingOriginalCity(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x2aac240
    void CheckIfOccupyingCities(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2aa7440
    bool IsOccupyingOriginalFriendCity(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aac370
    bool IsOccupyingOriginalCapital(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2429bc0
    int GetNumCitiesRazed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x281a3d0
    void ChangeNumCitiesRazed(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2429b10
    int GetNumCitiesLiberated(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x281a2f0
    void ChangeNumCitiesLiberated(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2aac450
    bool CanLiberateCityTo(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2425080
    int GetNumTilesCultureBombed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2be5b50
    void ChangeNumTilesCultureBombed(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2aa7510
    bool IsWarOnAlliedCityState(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa75c0
    int GetEraLeadOver(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa7640
    bool AreAdjacentEmpires(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x206df80
    int NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa77e0
    bool HasGoldenAgeWithCommemorationType(GameCore::CommemorationTypes eCommemoration) const;
    // XP2 declaration 0x2aac4e0
    int GetGrievancesFromPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aaacc0
    void ApplyGrievancesFromPlayer(GameCore::PlayerTypes ePlayer, int iDelta, const char * szDescriptionKey, const char * descriptArgKey, bool bAppend);
    // XP2 declaration 0x2aac520
    void ForgiveGrievancesFromPlayer(GameCore::PlayerTypes ePlayer, int iGrievanceDrop, const char * szDescriptionKey, const char * descriptArgKey, bool bAppend);
    // XP2 declaration 0x2426310
    int GetWarmongerModifierWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aac690
    int ComputeDOWWarmongerPoints(GameCore::PlayerTypes eWarRecipient, GameCore::WarTypes warType) const;
    // XP2 declaration 0x2aac7b0
    int ComputeCityWarmongerPoints(const GameCore::City::Instance * pkNewCity, GameCore::PlayerTypes ePreviousOwner, GameCore::WarTypes warType, bool RazeCity) const;
    // XP2 declaration 0x2aacc20
    bool HasConqueredMinor() const;
    // XP2 declaration 0x2aacd00
    bool HasActiveDOWOnMinor() const;
    // XP2 declaration 0x2aac1f0
    int GetWarWearinessFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2aa6e90
    void ChangeWarWearinessFrom(GameCore::PlayerTypes ePlayer, int iDelta, const char * reason);
    // XP2 declaration 0x28e12a0
    int GetEnemyWarWearinessMultiplier() const;
    // XP2 declaration 0x2423240
    void ChangeEnemyWarWearinessMultiplier(int iDelta);
    // XP2 declaration 0x28e12b0
    int GetDomesticWarWearinessMultiplier() const;
    // XP2 declaration 0x2423260
    void ChangeDomesticWarWearinessMultiplier(int iDelta);
    // XP2 declaration 0x28e1290
    int GetOverallWarWearinessMultiplier() const;
    // XP2 declaration 0x2423280
    void ChangeOverallWarWearinessMultiplier(int iDelta);
    // XP2 declaration 0x2aa2f80
    void ApplyWarWeariness();
    // XP2 declaration 0x2aaebc0
    int GetCityWarWeariness(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2ab8a90
    int GetJointWarExperienceRange() const;
    // XP2 declaration 0x24216e0
    void ChangeJointWarExperienceRange(int iDelta);
    // XP2 declaration 0x2ab8aa0
    int GetJointWarPlunderMultiplier() const;
    // XP2 declaration 0x2421710
    void ChangeJointWarPlunderMultiplier(int iDelta);
    // XP2 declaration 0x2aad070
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> GetJointWarExperiencePartners(GameCore::PlayerTypes eOpponent, int & iRange) const;
    // XP2 declaration 0x2aad2d0
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> GetJointWarPlunderPartners(GameCore::PlayerTypes eOpponent, int & iMultiplier) const;
    // XP2 declaration 0x2aa99f0
    bool IsJointWarTypeAllowed(GameCore::WarTypes eSharedWarType, GameCore::PlayerTypes ePartner, GameCore::PlayerTypes eOpponent) const;
    // XP2 declaration 0x2aa9bb0
    bool IsThirdPartyWarTypeAllowed(GameCore::WarTypes eSharedWarType, GameCore::PlayerTypes ePartner, GameCore::PlayerTypes eOpponent) const;
    int GetAlliedWarWarmongerDiscount() const;
    // XP2 declaration 0x2421510
    void ChangeAlliedWarWarmongerDiscount(int iDelta);
    // XP2 declaration 0x2ab7420
    int GetMaxWarmongerPercent() const;
    // XP2 declaration 0x2421750
    void SetMaxWarmongerPercent(int iValue);
    GameCore::FixedPoint GetWarmongerScalingMultiplier() const;
    // XP2 declaration 0x2428e40
    void SetWarmongerScalingMultiplier(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x289be70
    bool IsNoOccupationPenalties() const;
    // XP2 declaration 0x2421780
    void SetNoOccupationPenalties(bool bNewValue);
    // XP2 declaration 0x2988420
    bool IsAlliancesProvideSharedVis() const;
    // XP2 declaration 0x2428a80
    void SetAlliancesProvideSharedVis(bool bNewValue);
    // XP2 declaration 0x2ab7400
    int GetGrievanceGenerationModifier() const;
    // XP2 declaration 0x242bdb0
    void ChangeGrievanceGenerationModifier(int iDelta);
    // XP2 declaration 0x2988a10
    int GetGrievanceDecayModifier() const;
    // XP2 declaration 0x242bd80
    void ChangeGrievanceDecayModifier(int iDelta);
    // XP2 declaration 0x2988960
    bool IsGrievanceDecayDisabled() const;
    // XP2 declaration 0x242d3e0
    void SetGrievanceDecayDisabled(bool bNewValue);
    // XP2 declaration 0x2910560
    GameCore::Player::DiplomacyBlackboard & GetBlackboard();
    // XP2 declaration 0x2423810
    GameCore::Player::DiplomacyBlackboard & EditBlackboard();
    // XP2 declaration 0x206da50
    const GameCore::Player::DiplomacyBlackboard & GetBlackboard() const;
    // XP2 declaration 0x2aad330
    void SetVisibilityOn(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes newVis);
    // XP2 declaration 0x206dec0
    GameCore::DiplomaticVisibilityTypes GetVisibilityOn(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2ab76e0
    void SetVisibilitySource(GameCore::PlayerTypes player, int newSrc);
    // XP2 declaration 0x2ab7710
    GameCore::DiplomaticVisibilitySources GetVisibilitySource(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2aad3b0
    int GetNumGossipReports(GameCore::PlayerTypes ePlayer, GameCore::GossipTypes eGossipType) const;
    // XP2 declaration 0x2aad450
    void IncrementGossipReports(GameCore::PlayerTypes ePlayer, GameCore::GossipTypes eGossipType);
    // XP2 declaration 0x2aad560
    bool IsVisibilitySourceActive(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticVisibilitySources eSource) const;
    // XP2 declaration 0x2aad820
    void RecheckVisibilityOnAll();
    // XP2 declaration 0x2aa63e0
    void RecheckVisibilityOn(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2aad880
    void RecordVisibilityLevels();
    // XP2 declaration 0x2aae9b0
    void AddDynamicVisibility(int iValue, GameCore::DiplomaticVisibilitySources eSource, GameCore::DiplomaticSourceTypes eSourceType);
    // XP2 declaration 0x2aae9e0
    void RemoveDynamicVisibility(GameCore::DiplomaticVisibilitySources eSource);
    // XP2 declaration 0x2aad7a0
    GameCore::Player::DynamicBonusList GetDynamicVisibility(GameCore::DiplomaticVisibilitySources eSource) const;
    // XP2 declaration 0x2aa39f0
    void SendKudoTo(GameCore::PlayerTypes player, uint kudoHash, bool bIsHiddenAgenda);
    // XP2 declaration 0x2aa3ae0
    void SendWarningTo(GameCore::PlayerTypes player, uint warningHash, bool bIsHiddenAgenda);
    // XP2 declaration 0x2aaeab0
    bool HasFavorFor(uint warningHash) const;
    // XP2 declaration 0x2aaec30
    GameCore::AI::DiplomaticStates GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const;
    // XP2 declaration 0x2aaec60
    void AddPromiseData(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType, int iTurnPromiseMade, bool bPromiseSkipped);
    // XP2 declaration 0x2aac130
    void UpdatePromise(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2aa88e0
    bool IsPromiseMade(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType, int * out_TurnPromiseMade, bool * out_IsPromiseBroken, bool * out_IsPromiseSkipped) const;
    // XP2 declaration 0x2aa8aa0
    bool GetLastPromiseMade(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType, int * out_TurnPromiseMade, bool * out_IsPromiseBroken) const;
    // XP2 declaration 0x2aa89a0
    int GetIncursionsSince(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType, int turnNum, GameCore::Player::IncursionsList * pOutIncursionList) const;
    // XP2 declaration 0x2aabf20
    void AddIncursionData(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType, int iTurnMade);
    // XP2 declaration 0x2aadd90
    void UpdateIncursionData();
    // XP2 declaration 0x2aaf140
    void ClearIncursionData(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2aadad0
    void ClearIncursionData(GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2aaf220
    void AddEspionageIncursion(GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2aaf2a0
    int GetCurrentDiplomaticYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2aaf400
    void AddDiplomaticYieldModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, GameCore::YieldTypes eYield, int iYieldModifier, bool bStackWithOtherDiploYieldModifiers);
    // XP2 declaration 0x2aaf440
    void RemoveDiplomaticYieldModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, GameCore::YieldTypes eYield, int iYieldModifier, bool bStackWithOtherDiploYieldModifiers);
    // XP2 declaration 0x2aaf540
    int GetCurrentDiplomaticMovementModifier() const;
    // XP2 declaration 0x2aaf630
    void AddDiplomaticMovementModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iExtraMoves);
    // XP2 declaration 0x2aaf660
    int GetCurrentDiplomaticCombatModifier(bool bReligiousCombat) const;
    // XP2 declaration 0x2aaf780
    void AddDiplomaticCombatModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iCombatBonus, bool bReligiousOnly);
    // XP2 declaration 0x2429330
    int GetTurnLastWarInitiated() const;
    void SetTurnLastWarInitiated(int);
    // XP2 declaration 0x2429340
    int GetTurnLastWarReceived() const;
    void SetTurnLastWarReceived(int);
    int GetTurnLastCityLiberated() const;
    void SetTurnLastCityLiberated(int);
    // XP2 declaration 0x2423680
    int GetTurnLastSurpriseWarInitiated() const;
    void SetTurnLastSurpriseWarInitiated(int);
    int GetTurnLastLiberationWarInitiated() const;
    void SetTurnLastLiberationWarInitiated(int);
    int GetTurnLastProtectorateWarInitiated() const;
    void SetTurnLastProtectorateWarInitiated(int);
    int GetTurnLastTerritorialWarInitiated() const;
    void SetTurnLastTerritorialWarInitiated(int);
    // XP2 declaration 0x2429320
    int GetNumWarsDeclared() const;
    void ChangeNumWarsDeclared(int);
    // XP2 declaration 0x2423670
    int GetNumSurpriseWarsDeclared() const;
    void ChangeNumSurpriseWarsDeclared(int);
    // XP2 declaration 0x2aaf9f0
    int GetYieldPerDelegation(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2aafa40
    int CalculateYieldPerDelegation(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2aafb30
    void ChangeYieldPerDelegation(int iAmount, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2aafb80
    int GetYieldPerEmbassy(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2aafbd0
    int CalculateYieldPerEmbassy(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2aafcc0
    void ChangeYieldPerEmbassy(int iAmount, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2aa8680
    bool GetDiploActionPrereqOverride(GameCore::AI::DiplomaticActions eAction, GameCore::CivicTypes & eCivic, GameCore::TechTypes & eTech) const;
    // XP2 declaration 0x2aaf7c0
    void AddDiploActionPrereqOverride(GameCore::AI::DiplomaticActions eAction, GameCore::CivicTypes eCivic, GameCore::TechTypes eTech);
    // XP2 declaration 0x242b0a0
    void ChangeBannedDiploActions(GameCore::AI::DiplomaticActions eAction, int iChange);
    // XP2 declaration 0x2aa72f0
    bool GetBannedDiploActions(GameCore::AI::DiplomaticActions eAction) const;
    // XP2 declaration 0x2aa7340
    bool GetBannedDiploActionsSpecificCivilizations(GameCore::AI::DiplomaticActions eAction, GameCore::CivilizationTypes eCiv) const;
    // XP2 declaration 0x2aaf7f0
    void AddBannedDiploActionsSpecificCivilizations(GameCore::AI::DiplomaticActions eAction, GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x2aaf820
    void RemoveBannedDiploActionsSpecificCivilizations(GameCore::AI::DiplomaticActions eAction, GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x2aaf8e0
    int CalcFavorPerTurnFromAlliances() const;
    // XP2 declaration 0x2ab8ad0
    int GetFavorPerDelegation() const;
    // XP2 declaration 0x2ab0e90
    int CalculateFavorPerDelegation() const;
    // XP2 declaration 0x242d6e0
    void ChangeFavorPerDelegation(int iNewValue);
    // XP2 declaration 0x2ab8ae0
    int GetFavorPerEmbassy() const;
    // XP2 declaration 0x2ab0f50
    int CalculateFavorPerEmbassy() const;
    // XP2 declaration 0x242d710
    void ChangeFavorPerEmbassy(int iNewValue);
    // XP2 declaration 0x2ab1010
    bool IsBlockedEntry(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2ab1030
    void SetBlockedEntry(GameCore::UnitTypes eUnit, bool bNewValue);
private:
    // XP2 declaration 0x2aa2e80
    void DoWarWearinessDecay();
    // XP2 declaration 0x2aa3bf0
    void UpdateAvailableCasusBelli();
    // XP2 declaration 0x2aa6dd0
    void ResetOccupiedCities(GameCore::PlayerTypes eOpponent);
    // XP2 declaration 0x2aacbf0
    int AdjustCityWarmongerBySize(int iWarmongerPoints, const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2aae920
    int AdjustAnyWarmongerByFriendship(int iWarmongerPoints, GameCore::PlayerTypes eOpponent) const;
    // XP2 declaration 0x2aa1980
    void OnPlayersMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2);
    // XP2 declaration 0x2aa1a50
    void OnPlayerDestroyed(GameCore::Player::Instance * player);
    // XP2 declaration 0x2aa1af0
    void StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x2aa1b40
    void EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID, GameCore::Player::CityID destinationCityID, bool successfulCompletion);
    // XP2 declaration 0x2aa1b90
    void TechResearched(const GameCore::Player::Instance * player, GameCore::TechTypes eTech);
    // XP2 declaration 0x2aa1c40
    void CivicCulturevated(const GameCore::Player::Instance * player, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2aa1db0
    void OnPlayerTurnStart(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2aa1df0
    void OnCityBuilt(const GameCore::City::Instance * pCity, bool bCopiedCity);
    // XP2 declaration 0x2aa2070
    void OnNukeUsed(const GameCore::Player::Instance * aggressor, const GameCore::PlotCoord & target, const GameCore::WMDTypes eWMD);
    // XP2 declaration 0x2aa2500
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city);
    // XP2 declaration 0x2aa20c0
    void OnCityOccupied(GameCore::PlayerTypes oldOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2aa22c0
    void OnLastCityOccupied(GameCore::PlayerTypes oldOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2aa27f0
    void OnCityRazed(GameCore::PlayerTypes eOwnerBeforeOccupation, GameCore::City::Instance * city);
    // XP2 declaration 0x2aa2730
    void OnCityCeded(GameCore::PlayerTypes eOwnerBeforeOccupation, const GameCore::City::Instance * city);
    // XP2 declaration 0x2aa2a70
    void OnCityReturned(GameCore::PlayerTypes conqueror, const GameCore::City::Instance * city);
    // XP2 declaration 0x2aa2b20
    void OnPlayerConnected(GameCore::PlayerTypes player);
    // XP2 declaration 0x2aae730
    void BreakPromise(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2aaf080
    void ClearPromiseData(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2aad9d0
    void ClearPromiseData(GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2aada50
    void ClearLastPromiseData(GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2aadb50
    void ProcessPromises();
    // XP2 declaration 0x2aafd10
    void OnPromiseBroken(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2ab0800
    void OnPromiseKept(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2ab03b0
    void OnPromiseBehaviorRepeated(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x2aaef30
    void RecordLastPromiseData(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType, int iTurnPromiseMade);
    // XP2 declaration 0x2aad0d0
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> GetJointWarPartners(GameCore::PlayerTypes eOpponent, int & iMultiplier, int & iRange) const;
    // XP2 declaration 0x2aa9090
    static void RemovePendingNotificationsForAction(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Player::NotificationID kNotificationID);
};

} // namespace GameCore::Player

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DiploVisibilityAddition::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iAmount=%i, m_eSource=%i, m_eSourceType=%i",
        m_iAmount, m_eSource, m_eSourceType);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString CityWarWeariness::toString() const {
    AutoVariableString text;
    text.sprintf("m_cityID=%u, m_iAmenitiesLost=%i", m_cityID, m_iAmenitiesLost);
    return text;
}
}

namespace GameCore::Player {
inline OldPromiseData_Do_Not_Use::OldPromiseData_Do_Not_Use() : m_TurnMade(0), m_bPromiseSkipped(false), m_bPromiseBroken(false) {}
}

namespace GameCore::Player {
inline PromiseData::PromiseData()
    : m_TurnMade(0), m_bPromiseSkipped(false), m_bPromiseBroken(false),
      m_bPromiseBrokenNotificationSent(false), m_bPromiseReportRepeatOffense(false), m_TurnBroken(-1) {}
}
namespace GameCore::Player {
inline AutoVariableString PromiseData::toString() const {
    AutoVariableString text;
    text.sprintf("m_TurnMade=%d, m_bPromiseSkipped=%d, m_bPromiseBroken=%d, m_bPromiseBrokenNotificationSent=%d, m_bPromiseReportRepeatOffense=%d, m_TurnBroken=%d",
        m_TurnMade, m_bPromiseSkipped, m_bPromiseBroken, m_bPromiseBrokenNotificationSent,
        m_bPromiseReportRepeatOffense, m_TurnBroken);
    return text;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab80d0
inline IncursionData::IncursionData()
    : m_TurnMade(0) {}

inline AutoVariableString IncursionData::toString() const {
    AutoVariableString text;
    text.sprintf("m_TurnMade=%d", m_TurnMade);
    return text;
}
}

namespace GameCore::Player {
inline CasusBelliData::CasusBelliData()
    : m_bHolyWar(false),
      m_bReconquestWar(false),
      m_bLiberationWar(false),
      m_bProtectorateWar(false),
      m_bColonialWar(false),
      m_bTerritorialWar(false),
      m_bGoldenAgeWar(false),
      m_bRetributionWar(false),
      m_bIdeologicalWar(false) {}
}
namespace GameCore::Player {
inline AutoVariableString CasusBelliData::toString() const {
    AutoVariableString text;
    text.sprintf("m_bHolyWar=%d, m_bReconquestWar=%d, m_bLiberationWar=%d, m_bProtectorateWar=%d, m_bColonialWar=%d, m_bTerritorialWar=%d, m_bGoldenAgeWar=%d, m_bRetributionWar=%d, m_bIdeologicalWar=%d",
        m_bHolyWar, m_bReconquestWar, m_bLiberationWar, m_bProtectorateWar, m_bColonialWar,
        m_bTerritorialWar, m_bGoldenAgeWar, m_bRetributionWar, m_bIdeologicalWar);
    return text;
}
}

namespace GameCore::Player {
inline MessageData::MessageData()
    : m_isKudo(true),
      m_recipient(PlayerTypes(-1)),
      m_messageHash(0),
      m_isHiddenAgenda(false) {}
}
namespace GameCore::Player {
inline AutoVariableString MessageData::toString() const {
    AutoVariableString text;
    text.sprintf("kudo=%s to %d, hidden = %s, hash= %d",
        (m_isKudo ? "true" : "false"), m_recipient, (m_isHiddenAgenda ? "true" : "false"),
        m_messageHash);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString DiplomaticYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_eYieldType=%i, m_iYieldModifier=%i, m_bStackWithOtherDiploYieldModifiers=%i",
        m_eSource, m_iTurnsActive, m_eYieldType, m_iYieldModifier,
        m_bStackWithOtherDiploYieldModifiers);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString DiplomaticMovementModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i",
        m_eSource, m_iTurnsActive, m_iExtraMoves);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString DiplomaticCombatModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_iExtraMoves=%i, m_bReligiousOnly=%i",
        m_eSource, m_iTurnsActive, m_iCombatBonus, m_bReligiousOnly);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString DiploActionPrereqOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eWarType=%i, m_eCivicType=%i, m_eTechType=%i",
        m_eDiploAction, m_eCivicType, m_eTechType);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString BannedDiploActionsSpecificCivilizations::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDiplocation=%i, m_eCivilization=%i", m_eDiploAction, m_eCivilization);
    return text;
}
}

namespace GameCore::Player {
inline PlayerDiploInitParameters::PlayerDiploInitParameters()
    : m_bIsScratch(false), m_bSerialization(false) {}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x27cf1e0
inline const Instance & Diplomacy::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2ab6e00
inline Instance & Diplomacy::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Player {
inline void Diplomacy::SetNoOccupationPenalties(bool value) {
    m_bNoOccupationPenalties = value;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceTourismMultiplier(int rate) { m_AllianceTourismMultiplier = rate; }
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesLiberated(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesLiberated.edit()[static_cast<std::int64_t>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit()[static_cast<std::int64_t>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes player) const {
    return m_diplomaticVisibility.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::Player {
inline int Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const {
    return m_iNukesUsedAgainstYou.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliedWarWarmongerDiscount(int iDelta) {
    m_iAlliedWarWarmongerDiscount += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarExperienceRange(int iDelta) {
    m_iJointWarExperienceRange += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarPlunderMultiplier(int iDelta) {
    m_iJointWarPlunderMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetMaxWarmongerPercent(int iValue) {
    m_iMaxWarmongerPercent = iValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeEnemyWarWearinessMultiplier(int iDelta) {
    m_iEnemyWarWearinessMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeDomesticWarWearinessMultiplier(int iDelta) {
    m_iDomesticWarWearinessMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeOverallWarWearinessMultiplier(int iDelta) {
    m_iOverallWarWearinessMultiplier += iDelta;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumSurpriseWarsDeclared() const {
    return m_iNumSurpriseWarsDeclared.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastSurpriseWarInitiated() const {
    return m_iTurnLastSurpriseWarInitiated.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumTilesCultureBombed(GameCore::PlayerTypes ePlayer) const {
    return m_iTilesCultureBombed.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetWarmongerModifierWith(GameCore::PlayerTypes ePlayer) const {
    return GetGrievancesFromPlayer(ePlayer);
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForCommonEnemyModifier(int iChange) {
    m_iAlliancePointsForCommonEnemyModifier += iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsModifier(int iChange) {
    m_iAlliancePointsForModifier += iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForTradeModifier(int iChange) {
    m_iAlliancePointsForTradeModifier += iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAlliancesProvideSharedVis(bool bNewValue) {
    m_bAllAlliancesProvideSharedVis = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceCultureMultiplier(int multiplier) {
    m_AllianceCultureMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceEnvoysIncrease(int multiplier) {
    m_AllianceEnvoysMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceReligiousPressureIncrease(int multiplier) {
    m_AllianceReligiousPressureMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceResearchTurns(int turns) {
    m_AllianceResearchTurns = turns;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceScienceMultiplier(int multiplier) {
    m_AllianceScienceMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceFaithFromCitizens(int multiplier) {
    m_AllianceFaithPerCitizen = multiplier;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumWarsDeclared() const {
    return m_iNumWarsDeclared.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastWarInitiated() const {
    return m_iTurnLastWarInitiated.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastWarReceived() const {
    return m_iTurnLastWarReceived.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumCitiesLiberated(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesLiberated.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumCitiesRazed(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesRazed.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceDecayModifier(int iDelta) {
    m_iGrievanceDecayModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceGenerationModifier(int iDelta) {
    m_iGrievanceGenerationModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetGrievanceDecayDisabled(bool bNewValue) {
    m_bGrievanceDecayDisabled = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerDelegation(int iNewValue) {
    m_iFavorPerDelegation += iNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerEmbassy(int iNewValue) {
    m_iFavorPerEmbassy += iNewValue;
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsNoOccupationPenalties() const {
    return m_bNoOccupationPenalties.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetOverallWarWearinessMultiplier() const {
    return m_iOverallWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetEnemyWarWearinessMultiplier() const {
    return m_iEnemyWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetDomesticWarWearinessMultiplier() const {
    return m_iDomesticWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAllianceResearchTurns() const {
    return m_AllianceResearchTurns.get();
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsAlliancesProvideSharedVis() const {
    return m_bAllAlliancesProvideSharedVis.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsForTradeModifier() const {
    return m_iAlliancePointsForTradeModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsForCommonEnemyModifier() const {
    return m_iAlliancePointsForCommonEnemyModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsModifier() const {
    return m_iAlliancePointsForModifier.get();
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumTilesCultureBombed(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_iTilesCultureBombed.edit()[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetWarmongerScalingMultiplier(GameCore::FixedPoint xNewValue) {
    m_xWarmongerScalingMultiplier = xNewValue;
}
}
inline bool GameCore::Player::Diplomacy::CanEnforceBorders() const { return m_bCanEnforceBorders.get(); }
namespace GameCore::Player {
inline void Diplomacy::ChangeBannedDiploActions(AI::DiplomaticActions eAction, int iChange) {
#if defined(_WIN32)
    if (unsigned(eAction) < m_aiBannedDiploActions.get().size())
        m_aiBannedDiploActions.edit()[unsigned(eAction)] += iChange;
#else
    m_aiBannedDiploActions.edit()[unsigned(eAction)] += iChange;
#endif
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarExperienceRange() const {
    return m_iJointWarExperienceRange.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarPlunderMultiplier() const {
    return m_iJointWarPlunderMultiplier.get();
}
}

namespace GameCore::Player {
inline int Diplomacy::GetGrievanceGenerationModifier() const {
    return m_iGrievanceGenerationModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetMaxWarmongerPercent() const {
    return m_iMaxWarmongerPercent.get();
}
}
namespace GameCore::Player {
inline void Diplomacy::SetVisibilitySource(GameCore::PlayerTypes player, int newSrc) {
    m_visibilitySource.edit()[static_cast<size_t>(player)] = static_cast<DiplomaticVisibilitySources>(newSrc);
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilitySources Diplomacy::GetVisibilitySource(GameCore::PlayerTypes player) const {
    return m_visibilitySource.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetFavorPerDelegation() const {
    return m_iFavorPerDelegation.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetFavorPerEmbassy() const {
    return m_iFavorPerEmbassy.get();
}
}

// Linux XP2 RVA 0x2988960
inline bool GameCore::Player::Diplomacy::IsGrievanceDecayDisabled() const {
    return m_bGrievanceDecayDisabled.get();
}

// Linux XP2 RVA 0x2988a10
inline int GameCore::Player::Diplomacy::GetGrievanceDecayModifier() const {
    return m_iGrievanceDecayModifier.get();
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2423810
inline DiplomacyBlackboard& Diplomacy::EditBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x2910560
inline GameCore::Player::DiplomacyBlackboard & Diplomacy::GetBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x206da50
inline const GameCore::Player::DiplomacyBlackboard & Diplomacy::GetBlackboard() const {
    return m_blackboard.get();
}

// XP2 declaration 0x2aaf200
int GetNumberOfTurnsIncurionIsRemembered(GameCore::PromiseTypes ePromiseType);
// XP2 declaration 0x2aaf9b0
int GetPromiseCompletionTurns(GameCore::PromiseTypes ePromiseType);
// XP2 declaration 0x2aaf9a0
int GetPromiseComplianceAllowanceTurns(GameCore::PromiseTypes ePromiseType);

} // namespace GameCore::Player
