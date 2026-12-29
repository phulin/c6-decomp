#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player {

enum class CivicBoostNotificationTypes : uint { CivicIndex = static_cast<uint>(-455520488), CivicProgress = static_cast<uint>(-1511434349), CivicSource = static_cast<uint>(-376991210), };

} // namespace GameCore::Player

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

class GovernmentSlot {
public:
    GameCore::GovernmentSlotTypes m_eSlotType;
    GameCore::PolicyTypes m_ePolicyType;
    // XP2 declaration 0x2a819a0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class GovernmentSlotReplacement {
public:
    GameCore::GovernmentSlotTypes m_eReplacedSlotType;
    GameCore::GovernmentSlotTypes m_eAddedSlotType;
    bool m_bReplacesAll;
    // XP2 declaration 0x2a81a00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class GovernmentTypeSlotModifier {
public:
    GameCore::GovernmentTypes m_eGovernmentType;
    GameCore::GovernmentSlotTypes m_eSlotType;
    int m_iDelta;
    // XP2 declaration 0x2a81a60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class TouristCount {
public:
    GameCore::PlayerTypes m_ePlayerTouristsFrom;
    int m_iTouristCount;
    // XP2 declaration 0x2a81ac0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class TourismLocation {
public:
    int m_iPlotIndex;
    int m_iLifetimeTourism;
    eastl::vector<GameCore::Player::TouristCount, eastl::allocator> m_aTouristCounts;
    // XP2 declaration 0x2a81b20
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class CultureBombTrigger {
public:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::ImprovementTypes m_eImprovement;
    bool m_bCapturesOwnedTerritory;
    // XP2 declaration 0x2a81340
    CultureBombTrigger();
    // XP2 declaration 0x2a81b80
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct FeatureUnlock {
    GameCore::FeatureTypes m_eFeature;
    GameCore::CivicTypes m_eCivic;
    // XP2 declaration 0x2a81be0
    AutoVariableString toString() const;
    // XP2 declaration 0x2a812a0
    FeatureUnlock();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class TourismIntoFavor {
public:
    int m_iTourism;
    int m_iFavor;
    // XP2 declaration 0x2a81760
    TourismIntoFavor();
    // XP2 declaration 0x2a81c40
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { class TourismIntoFavor; }

namespace GameCore::Player {

using TourismIntoFavorList = eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class GreatWorkObjectTourismModifier {
public:
    GameCore::GreatWorkObjectTypes m_eGreatWorkObjectType;
    int m_iTourismMod;
    bool m_bNoTourism;
    // XP2 declaration 0x2a7efa0
    GreatWorkObjectTourismModifier();
    // XP2 declaration 0x2a81ca0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class PolicyFavor {
public:
    GameCore::PolicyTypes m_ePolicy;
    int m_iFavorPerTurn;
    // XP2 declaration 0x2a81880
    PolicyFavor();
    // XP2 declaration 0x2a81d00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class BuildingFavor {
public:
    GameCore::BuildingTypes m_eBuilding;
    int m_iFavorPerTurn;
    // XP2 declaration 0x2a81900
    BuildingFavor();
    // XP2 declaration 0x2a81d60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Exports { class PlayerCulture; }

class GameAttribute;
namespace GameCore::Cache::Player { class Culture; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class GovernmentSlot; }
namespace GameCore::Player { class GovernmentSlotReplacement; }
namespace GameCore::Player { class GovernmentTypeSlotModifier; }
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class Culture; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Culture &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Culture &);
}

namespace GameCore::Player {

class Culture {
    friend class ::GameCore::Exports::PlayerCulture;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Culture &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Culture &);
    friend class GameCore::Cache::Player::Culture;
    using CivicQueue = GameCore::Utilities::Queue<GameCore::CivicTypes, 4>;
public:
    enum InsertMode { EXCLUSIVE = 0, PREPEND = 1, APPEND = 2, };
    using GreatWorkList = ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> >;
private:
    FAutoArchiveClassContainer<GameCore::Player::Culture> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoVariable<int, GameCore::Player::Culture> m_iModifiedBoost;
    FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture> m_eCurrentGovernment;
    FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture> m_ePostAnarchyGovernment;
    FAutoVariable<int, GameCore::Player::Culture> m_iTurnAdopted;
    FAutoVariable<int, GameCore::Player::Culture> m_iAnarchyEndTurn;
    bool m_bGovernmentChangeConsidered;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abGovernmentUnlocked;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aiGovernmentUsageCount;
    FAutoVariable<::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aLastGovernmentUsed;
    FAutoVariable<::Types::Vector<GameCore::Player::GovernmentSlot, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aActivePolicies;
    FAutoVariable<::Types::Vector<GameCore::Player::GovernmentSlot, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aPreviousGovernmentPolicies;
    FAutoVariable<::Types::Vector<GameCore::Player::GovernmentSlot, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aModifiedSlots;
    FAutoVariable<::Types::Vector<GameCore::Player::GovernmentSlot, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aModifiedRemovedSlots;
    FAutoVariable<::Types::Vector<GameCore::Player::GovernmentSlotReplacement, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aReplacedSlots;
    FAutoVariable<::Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aGovernmentTypeModifiedSlots;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abPolicyUnlocked;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abPolicyPurchased;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abPolicyHasBeenEnacted;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abPolicyIsInPlace;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abPolicyBanned;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abHasCivic;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abBoostTriggered;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_axCulturalProgress;
    FAutoVariable<unsigned int, GameCore::Player::Culture> m_uiCivicArraySize;
    FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture> m_kCivicQueue;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_xCulturalOverflow;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_xCultureRateChange;
    FAutoVariable<bool, GameCore::Player::Culture> m_bCivicCompletedThisTurn;
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture> m_eCivicCompletedThisTurn;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_axTourismOn;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_abDominantOver;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Culture> m_aiTurnsUntilDominant;
    FAutoVariable<int, GameCore::Player::Culture> m_iTourismModifier;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_axCachedAllianceTourismBonus;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_axCachedAllianceCultureBonus;
    FAutoVariable<int, GameCore::Player::Culture> m_iReligiousTourismReduction;
    FAutoVariable<int, GameCore::Player::Culture> m_iOverallTourismReduction;
    FAutoVariable<int, GameCore::Player::Culture> m_bAlwaysFullReligiousTourism;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_xLifetimeCulture;
    FAutoVariable<int, GameCore::Player::Culture> m_iStaycationers;
    FAutoVariable<int, GameCore::Player::Culture> m_iLastTurnStaycationers;
    FAutoVariable<int, GameCore::Player::Culture> m_iLastTurnTouristsTo;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture> m_aTouristsFrom;
    FAutoVariable<int, GameCore::Player::Culture> m_iExtraTradeRouteTourismModifier;
    FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture> m_eAutoThemedBuilding;
    FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture> m_aTourismLocations;
    FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture> m_aCultureBombTriggers;
    FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture> m_aTourismIntoFavor;
    FAutoVariable<bool, GameCore::Player::Culture> m_bCultureBombConvertsCity;
    FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture> m_aUnlockFeatures;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_xTourismNationalParksModifier;
    FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture> m_aGreatWorkObjectTourismModifiers;
    FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture> m_aPolicyFavorList;
    FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture> m_aBuildingFavorList;
    FAutoVariable<int, GameCore::Player::Culture> m_iTurnLastPolicyChange;
    FAutoVariable<int, GameCore::Player::Culture> m_iNumRandomCivicBoostsOnNewEra;
    FAutoVariable<int, GameCore::Player::Culture> m_iFreeCivicBoostWonderEra;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Culture> m_iOtherGovernmentIntoleranceMultiplier;
    FAutoVariable<int, GameCore::Player::Culture> m_iOtherGovernmentIntoleranceModifier;
    FAutoVariable<int, GameCore::Player::Culture> m_iNumCivicsRepeated;
    FAutoVariable<int, GameCore::Player::Culture> m_iAutoThemedBuildingsWithXSlots;
    FAutoVariable<int, GameCore::Player::Culture> m_iAutoThemedWondersWithXSlots;
    FAutoVariable<int, GameCore::Player::Culture> m_iAllGreatWorksTourismModifier;
    FAutoVariable<int, GameCore::Player::Culture> m_iAllGreatWorksYieldModifier;
public:
    // XP2 declaration 0x2a6fdd0
    Culture(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a71590
    ~Culture();
    // XP2 declaration 0x2a718a0
    GameCore::Player::Culture & operator=(const GameCore::Player::Culture & rhs);
    // XP2 declaration 0x2a71d60
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a71e00
    void Uninitialize();
    // XP2 declaration 0x2a6f5e0
    void Reset();
    // XP2 declaration 0x2a80080
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2a80c00
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2a71e10
    void DoCulture();
    // XP2 declaration 0x2a73140
    void ObsoletePolicies();
    // XP2 declaration 0x2a736c0
    void DoEndTurn();
    // XP2 declaration 0x2a736e0
    GameAttribute CalculateCultureYield(bool bIncludeSteps) const;
    // XP2 declaration 0x2a723d0
    GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x2a804e0
    GameCore::FixedPoint GetCultureRateChange() const;
    // XP2 declaration 0x2b35540
    void ChangeCultureRateChange(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2a73ba0
    void SetCultureRateChange(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x27cb400
    GameCore::FixedPoint GetLifetimeCulture() const;
    // XP2 declaration 0x2a743e0
    GameCore::GovernmentTypes GetCurrentGovernment() const;
    // XP2 declaration 0x2a743f0
    bool CanChangeGovernment(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2a74490
    bool CanChangeGovernmentAtAll() const;
    // XP2 declaration 0x2a72100
    bool SetCurrentGovernment(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2a812e0
    int GetTurnAdopted() const;
    // XP2 declaration 0x27cb5d0
    bool GovernmentChangeConsidered() const;
    // XP2 declaration 0x2a750f0
    void SetGovernmentChangeConsidered(bool bNewValue);
    // XP2 declaration 0x2a75120
    int GetNumPolicySlots() const;
    // XP2 declaration 0x2a75150
    int GetNumPolicySlotsSpecificType(GameCore::GovernmentSlotTypes eGovernmentSlot) const;
    // XP2 declaration 0x2a74de0
    int GetNumPolicySlotsOpen() const;
    // XP2 declaration 0x2a751b0
    void SetModifiedPolicySlot(GameCore::GovernmentSlotTypes eGovSlot, bool bAddSlot);
    // XP2 declaration 0x2a75290
    void RemoveModifiedPolicySlot(GameCore::GovernmentSlotTypes eGovSlot, bool bAddSlot);
    // XP2 declaration 0x2a75370
    void SetReplacedPolicySlot(GameCore::GovernmentSlotTypes eReplacedSlot, GameCore::GovernmentSlotTypes eAddedSlot, bool bReplacesAll);
    // XP2 declaration 0x2a753e0
    void RemoveReplacedPolicySlot(GameCore::GovernmentSlotTypes eReplacedSlot, GameCore::GovernmentSlotTypes eAddedSlot);
    // XP2 declaration 0x2a754b0
    bool CanFillAllPolicySlots() const;
    // XP2 declaration 0x2a757f0
    void SetGovernmentTypeSlotModifier(GameCore::GovernmentTypes eGovernmentType, GameCore::GovernmentSlotTypes eSlotType, bool bAddSlot);
    // XP2 declaration 0x2a758f0
    void RemoveGovernmentTypeSlotModifier(GameCore::GovernmentTypes eGovernmentType, GameCore::GovernmentSlotTypes eSlotType, bool bAddSlot);
    // XP2 declaration 0x2a759d0
    bool IsPolicyUnlocked(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a74e40
    bool CanPolicyBeSlotted(GameCore::PolicyTypes ePolicy, GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2a74440
    bool IsGovernmentUnlocked(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x21d5ae0
    bool GetGovernmentUsageCount(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2a748d0
    int GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x27cb5a0
    int GetAnarchyEndTurn() const;
    // XP2 declaration 0x2a74900
    void PlaceInAnarchy(int iDuration);
    // XP2 declaration 0x2a803f0
    void EndAnarchy();
    // XP2 declaration 0x27cb420
    bool IsInAnarchy() const;
    // XP2 declaration 0x2a73570
    bool IsPolicyObsolete(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a75ba0
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a75bb0
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2a75bc0
    void UnlockPolicy(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a75c10
    void LockPolicy(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a75c60
    void UnlockGovernment(GameCore::GovernmentTypes eGovernment);
    void SetBuiltGovBuilding(GameCore::GovernmentTypes);
    void SetBuiltGovBuilding();
    // XP2 declaration 0x2a75cb0
    int GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a75b20
    bool HasPolicy(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a75b60
    bool HasGovernment(GameCore::GovernmentTypes eGovernment) const;
    bool HasBuiltGovBuildingInGovernment(GameCore::GovernmentTypes) const;
    bool HasBuiltGovBuildingInGovernment() const;
    // XP2 declaration 0x2a75dd0
    int GetNumPoliciesUnlocked() const;
    // XP2 declaration 0x2a756f0
    int GetNumPoliciesUnlockedOfType(GameCore::GovernmentSlotTypes eGovernmentSlot) const;
    // XP2 declaration 0x2a75e30
    int GetNumPoliciesEnacted() const;
    // XP2 declaration 0x2a75e80
    int GetNumPoliciesEnactedSpecificType(GameCore::GovernmentSlotTypes eGovernmentSlot) const;
    // XP2 declaration 0x2a75f10
    int GetEnactPolicyCost(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a75f20
    GameCore::PolicyTypes GetSlotPolicy(int iSlotIndex) const;
    // XP2 declaration 0x2a75f60
    GameCore::GovernmentSlotTypes GetSlotType(int iSlotIndex) const;
    // XP2 declaration 0x2a75fa0
    bool CanSlotPolicy(GameCore::PolicyTypes ePolicy, int iSlotIndex) const;
    // XP2 declaration 0x2a760c0
    bool SlotPolicy(GameCore::PolicyTypes ePolicy, int iSlotIndex);
    // XP2 declaration 0x2a746a0
    void ClearPolicies(GameCore::GovernmentSlotTypes eSlotType);
    // XP2 declaration 0x2a745e0
    void StorePreviousGovernmentPolicies();
    // XP2 declaration 0x2a74500
    GameCore::Player::GovernmentSlot GetAppropriatePreviousGovernmentPolicy(GameCore::GovernmentSlotTypes eDesiredGovSlotType);
    // XP2 declaration 0x2a76230
    bool ClearPolicySlot(int iSlotIndex);
    // XP2 declaration 0x2a76320
    bool HasPolicyBeenEnacted(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a761f0
    void SetPolicyEnacted(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a73530
    bool IsPolicyActive(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a73680
    void SetPolicyActive(GameCore::PolicyTypes ePolicy, bool active);
    // XP2 declaration 0x2a76080
    bool IsPolicyBanned(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a76360
    void SetPolicyBanned(GameCore::PolicyTypes ePolicy, bool bBanned);
    // XP2 declaration 0x2a76420
    const char * GetTypeName(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a76450
    const char * GetTypeName(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2a76480
    const char * GetTypeName(GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2a73e70
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a764b0
    void SetCivic(GameCore::CivicTypes eCivic, bool bValue);
    // XP2 declaration 0x2a76c10
    void SetAllCivicsByPreviousEra(GameCore::EraTypes eEraType);
    // XP2 declaration 0x2a73d00
    int GetCultureCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a73d20
    GameCore::FixedPoint GetCulturalProgress(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a76d90
    bool SetCulturalProgress(GameCore::CivicTypes eCivic, GameCore::FixedPoint iNewValue);
    // XP2 declaration 0x2a72450
    bool ChangeCulturalProgress(GameCore::CivicTypes eCivic, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2a77300
    bool CanProgress(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a773d0
    bool IsCivicRevealed(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a774c0
    bool ChangeCurrentCulturalProgress(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2a73c00
    bool IsProgressingCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a73c40
    int GetTurnsLeftOnCurrentCivic() const;
    // XP2 declaration 0x2036610
    int GetTurnsLeft(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a73c60
    int GetTurnsLeft(GameCore::CivicTypes eCivic, GameCore::FixedPoint xScrollsPerTurn) const;
    // XP2 declaration 0x2a73d90
    int EstimateTurnsTo(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a73ed0
    void SetProgressingCivic(GameCore::CivicTypes eCivic, GameCore::Player::Culture::InsertMode eWhere);
    // XP2 declaration 0x2a74130
    void SetProgressingCivic(const GameCore::Player::Culture::CivicQueue & kCivics, GameCore::Player::Culture::InsertMode eWhere);
    // XP2 declaration 0x2a72420
    GameCore::CivicTypes GetProgressingCivic() const;
    // XP2 declaration 0x2a77500
    int GetPercentCompleteAllCivics() const;
    // XP2 declaration 0x2a77590
    int GetNumCivicsCompleted(bool bIncludeRepeatedCivics) const;
    // XP2 declaration 0x2420870
    void ChangeModifiedBoost(int iBoost);
    // XP2 declaration 0x2a81170
    int GetModifiedBoost() const;
    // XP2 declaration 0x2a76710
    bool HasBoostBeenTriggered(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a77600
    bool CanTriggerBoost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a76770
    void TriggerBoost(GameCore::CivicTypes eCivic, GameCore::BoostSource eSource);
    // XP2 declaration 0x2a776e0
    void ReverseBoost(GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2a77740
    void GrantRandomBoostsByEra(int iNumFreeBoosts, GameCore::EraTypes eStartEra, GameCore::EraTypes eEndEra);
    // XP2 declaration 0x2a779e0
    void GrantRandomBoostGoodyHut(int iNumFreeBoosts, GameCore::BoostSource eSource);
    // XP2 declaration 0x2a77cc0
    void GrantRandomCivics(int iNumCivics);
    // XP2 declaration 0x2a77e50
    void SetNumFreeCivicBoostOnNewEra(int numBoosts, bool applyImmediately);
    bool GetNumFreeCivicBoostOnNewEra();
    // XP2 declaration 0x2a81530
    int GetFreeCivicBoostWonderEra() const;
    // XP2 declaration 0x24211f0
    void ChangeFreeCivicBoostWonderEra(int iChange);
    // XP2 declaration 0x2a77ee0
    bool MoreCivics() const;
    // XP2 declaration 0x2a77f50
    bool HasCivicsFor(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x2a78050
    bool HasCivicsFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x2a78150
    bool HasCivicsFor(GameCore::ImprovementTypes improvement) const;
    // XP2 declaration 0x2a78250
    bool HasCivicsFor(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x2a78350
    bool HasFeaturesModifiedUnlock(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2a783c0
    GameCore::CivicTypes FindFeatureModifiedUnlock(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2a78410
    void SetFeatureModifiedUnlock(GameCore::FeatureTypes eFeature, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2036530
    const GameCore::Player::Culture::CivicQueue & GetCivicQueue() const;
    // XP2 declaration 0x203b960
    GameCore::Player::Culture::CivicQueue & EditCivicQueue();
    // XP2 declaration 0x27cb5b0
    bool CivicCompletedThisTurn() const;
    // XP2 declaration 0x2a75230
    void SetCivicCompletedThisTurn(bool bNewValue);
    // XP2 declaration 0x27cb5c0
    GameCore::CivicTypes GetCivicCompletedThisTurn() const;
    // XP2 declaration 0x2a78460
    bool CivicUnlocksGovernment(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2a784d0
    bool PolicyChangeMade() const;
    // XP2 declaration 0x2a74880
    void SetPolicyChangeMade(bool bNewValue);
    // XP2 declaration 0x2a784f0
    bool GovernmentChangeMade() const;
    // XP2 declaration 0x2a78520
    int GetCostToUnlockPolicies() const;
    // XP2 declaration 0x2a725c0
    void RecordTourism();
    // XP2 declaration 0x2a726a0
    void ApplyTourism();
    // XP2 declaration 0x2a72a70
    void CheckForDominance();
    // XP2 declaration 0x2a79450
    GameCore::FixedPoint GetTourismOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a790d0
    void ChangeTourismOn(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2a79140
    void RecomputeTourismOn(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a78be0
    GameCore::FixedPoint ComputeTourismOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x20de340
    bool IsDominantOver(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a814e0
    void SetDominantOver(GameCore::PlayerTypes ePlayer, bool bNewValue);
    // XP2 declaration 0x27cb540
    int GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a814b0
    void SetTurnsUntilDominant(GameCore::PlayerTypes ePlayer, int iNewValue);
    // XP2 declaration 0x2a792e0
    int ComputeTurnsUntilDominant(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a79360
    int GetTurnsUntilVictory() const;
    // XP2 declaration 0x2a79410
    int GetTourismModifier() const;
    // XP2 declaration 0x2a79430
    void ChangeTourismModifier(int iDelta);
    // XP2 declaration 0x2a81430
    bool IsAlwaysFullReligiousTourism() const;
    // XP2 declaration 0x2421540
    void SetAlwaysFullReligiousTourism(bool bNewValue);
    // XP2 declaration 0x2a81420
    int GetReligiousTourismReduction() const;
    // XP2 declaration 0x2421950
    void ChangeReligiousTourismReduction(int iDelta);
    // XP2 declaration 0x2a814a0
    int GetOverallTourismReduction() const;
    // XP2 declaration 0x242c550
    void ChangeOverallTourismReduction(int iDelta);
    // XP2 declaration 0x27cb430
    int GetExtraTradeRouteTourismModifier() const;
    // XP2 declaration 0x2421b70
    void ChangeExtraTradeRouteTourismModifier(int iDelta);
    // XP2 declaration 0x27cb5e0
    GameCore::BuildingTypes GetAutoThemedBuilding() const;
    // XP2 declaration 0x2421570
    void SetAutoThemedBuilding(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x203f060
    int GetStaycationers() const;
    // XP2 declaration 0x2a81400
    void ChangeStaycationers(int iDelta);
    // XP2 declaration 0x2a81510
    int GetLastTurnStaycationers() const;
    // XP2 declaration 0x2a803d0
    void SetLastTurnStaycationers(int iNewValue);
    // XP2 declaration 0x2a81520
    int GetLastTurnTouristsTo() const;
    // XP2 declaration 0x2a80410
    void SetLastTurnTouristsTo(int iNewValue);
    // XP2 declaration 0x27cb520
    int GetTouristsFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a7b700
    Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a73080
    int GetTouristsTo() const;
    // XP2 declaration 0x2428da0
    void ChangeTourismNationalParksModifier(int iModifier);
    // XP2 declaration 0x2a79a80
    GameCore::FixedPoint GetTourismNationalParksModifier() const;
    // XP2 declaration 0x2a79b40
    bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2869c10
    int GetAutoThemedBuildingsWithXSlots() const;
    // XP2 declaration 0x242b070
    void ChangeAutoThemedBuildingsWithXSlots(int iAmount);
    // XP2 declaration 0x2869c00
    int GetAutoThemedWondersWithXSlots() const;
    // XP2 declaration 0x242b050
    void ChangeAutoThemedWondersWithXSlots(int iAmount);
    // XP2 declaration 0x2869d70
    int GetAllGreatWorksTourismReplacement() const;
    // XP2 declaration 0x242ae70
    void ChangeAllGreatWorksTourismReplacement(int iAmount);
    // XP2 declaration 0x2869d60
    int GetAllGreatWorksYieldReplacement() const;
    // XP2 declaration 0x242aea0
    void ChangeAllGreatWorksYieldReplacement(int iAmount);
    // XP2 declaration 0x2a79c70
    void AddTourismAtPlot(int iPlotIndex, int iTourism);
    // XP2 declaration 0x2a727f0
    void DistributeTourists();
    // XP2 declaration 0x2a79df0
    int GetTouristsAt(int iPlotIndex) const;
    // XP2 declaration 0x2a79ed0
    Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x2a79f20
    int GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const;
    // XP2 declaration 0x2a7bee0
    bool HasGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding, int * pSlot) const;
    // XP2 declaration 0x2a7c070
    bool HasSlotForGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding) const;
    // XP2 declaration 0x2a7c160
    bool HasSlotsForGreatWorks(const GameCore::Player::Culture::GreatWorkList & itemsToAdd, const GameCore::Player::Culture::GreatWorkList & itemsToRemove, GameCore::GreatWorkListIndex additionalItem) const;
    // XP2 declaration 0x2a7c4f0
    bool ReceiveGreatWork(GameCore::GreatWorkListIndex iIndex);
    // XP2 declaration 0x2a7c5c0
    void GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList) const;
    void SetOtherGovernmentIntoleranceMultiplier(int);
    void SetOtherGovernmentIntoleranceModifier(int);
    // XP2 declaration 0x24217c0
    void ChangeOtherGovernmentIntoleranceMultiplier(int iDelta);
    // XP2 declaration 0x2421810
    void ChangeOtherGovernmentIntoleranceModifier(int iDelta);
    // XP2 declaration 0x2a7c610
    GameCore::FixedPoint GetOtherGovernmentIntoleranceMultiplier() const;
    // XP2 declaration 0x2a7c630
    int GetOtherGovernmentIntoleranceModifier(GameCore::GovernmentTypes GovA, GameCore::GovernmentTypes GovB) const;
    // XP2 declaration 0x2a734c0
    void CheckGovernmentNotifications();
    // XP2 declaration 0x2a78750
    void AddCultureBombTrigger(GameCore::BuildingTypes eBuilding, bool bCapturesOwnedTiles);
    // XP2 declaration 0x2a787a0
    void AddCultureBombTrigger(GameCore::DistrictTypes eDistrict, bool bCapturesOwnedTiles);
    // XP2 declaration 0x2a787f0
    void AddCultureBombTrigger(GameCore::ImprovementTypes eImprovement, bool bCapturesOwnedTiles);
    // XP2 declaration 0x2a78840
    void RemoveCultureBombTrigger(GameCore::BuildingTypes eBuilding, bool bCapturesOwnedTiles);
    // XP2 declaration 0x2a788e0
    void RemoveCultureBombTrigger(GameCore::DistrictTypes eDistrict, bool bCapturesOwnedTiles);
    // XP2 declaration 0x2a78980
    void RemoveCultureBombTrigger(GameCore::ImprovementTypes eImprovement, bool bCapturesOwnedTiles);
    // XP2 declaration 0x2a78a20
    bool IsCultureBombTrigger(GameCore::BuildingTypes eBuilding, bool * bCapturesOwnedTiles) const;
    // XP2 declaration 0x2a78aa0
    bool IsCultureBombTrigger(GameCore::DistrictTypes eDistrict, bool * bCapturesOwnedTiles) const;
    // XP2 declaration 0x2a78b50
    bool IsCultureBombTrigger(GameCore::ImprovementTypes eImprovement, bool * bCapturesOwnedTiles) const;
    // XP2 declaration 0x2420a90
    void SetCultureBombConvertsCity(bool bNewValue);
    // XP2 declaration 0x2be5b40
    bool DoesCultureBombConvertsCity() const;
    // XP2 declaration 0x2a79490
    void OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes eraType);
    // XP2 declaration 0x2a794e0
    void OnPlayerCivicCulturevated(GameCore::Player::Instance * player, GameCore::CivicTypes civicType);
    // XP2 declaration 0x2a79610
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2a796c0
    void OnPlayerCreatesBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2a79760
    void OnPlayerBuildingDestroyed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2a7c6a0
    void AddTourismIntoFavor(int iTourism, int iFavor);
    // XP2 declaration 0x2a7c6f0
    void RemoveTourismIntoFavor(int iTourism, int iFavor);
    // XP2 declaration 0x2a7c7b0
    int GetTourismIntoFavorCalculated() const;
    // XP2 declaration 0x2a7c890
    void SetFavorPerTurnFromPolicy(GameCore::PolicyTypes ePolicy, int iFavor);
    // XP2 declaration 0x2a7c930
    int GetFavorPerTurnFromPolicy(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a7c9a0
    int CalcFavorPerTurnFromCurrentPolicies() const;
    // XP2 declaration 0x2a7ca10
    void SetFavorPerTurnFromBuilding(GameCore::BuildingTypes eBuilding, int iFavor);
    // XP2 declaration 0x2a7cab0
    int GetFavorPerTurnFromBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a7cb20
    int CalcFavorPerTurnFromCurrentBuildings() const;
    // XP2 declaration 0x2a7cc60
    void SetGreatWorkObjectTourismModifier(GameCore::GreatWorkObjectTypes eGreatWorkObjectType, int iMod);
    // XP2 declaration 0x2a7ccc0
    void ChangeGreatWorkObjectTourismModifier(GameCore::GreatWorkObjectTypes eGreatWorkObjectType, int iModDelta);
    // XP2 declaration 0x2a7cd20
    int GetGreatWorkObjectTourismModifier(GameCore::GreatWorkObjectTypes eGreatWorkObjectType) const;
    // XP2 declaration 0x2a7cd90
    void SetGreatWorkObjectNoTourism(GameCore::GreatWorkObjectTypes eGreatWorkObjectType, bool bNoTourism);
    // XP2 declaration 0x2a7cdf0
    bool GetGreatWorkObjectNoTourism(GameCore::GreatWorkObjectTypes eGreatWorkObjectType) const;
private:
    // XP2 declaration 0x2a74960
    void BuildSlots(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2a791b0
    int ComputeTouristsFrom(const GameCore::Player::Instance * pkPlayer) const;
    // XP2 declaration 0x2a77240
    int GetTotalTouristsFromMyCiv() const;
    // XP2 declaration 0x2a79960
    int GetTheoreticalTouristsFrom(const GameCore::Player::Instance * pkPlayer) const;
};

} // namespace GameCore::Player

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString GovernmentSlot::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("SlotType: %i, Policy Type: %i", m_eSlotType, m_ePolicyType);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString GovernmentSlotReplacement::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Replaced Slot: %d, Added Slot: %d", m_eReplacedSlotType, m_eAddedSlotType);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString GovernmentTypeSlotModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Govt Type: %i, SlotType: %i, Delta: %i",
        m_eGovernmentType, m_eSlotType, m_iDelta);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString TourismLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Plot Index: %d, Lifetime Tourism: %d", m_iPlotIndex, m_iLifetimeTourism);
    return text;
}
}

namespace GameCore::Player {
inline CultureBombTrigger::CultureBombTrigger()
    : m_eBuilding(BuildingTypes(-1)), m_eDistrict(DistrictTypes(-1)),
      m_eImprovement(ImprovementTypes(-1)), m_bCapturesOwnedTerritory(true) {}
}
namespace GameCore::Player {
inline AutoVariableString CultureBombTrigger::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Building: %d, District: %d, Improvement: %d, CapturesOwnedTerritory: %d",
        m_eBuilding, m_eDistrict, m_eImprovement, m_bCapturesOwnedTerritory);
    return text;
}
}

namespace GameCore::Player {
inline FeatureUnlock::FeatureUnlock()
    : m_eFeature(FeatureTypes(-1)), m_eCivic(CivicTypes(-1)) {}
}
namespace GameCore::Player {
inline AutoVariableString FeatureUnlock::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eFeature=%i, m_eCivic=%i", m_eFeature, m_eCivic);
    return text;
}
}

namespace GameCore::Player {
inline TourismIntoFavor::TourismIntoFavor()
    : m_iTourism(0), m_iFavor(0) {}
}
namespace GameCore::Player {
inline AutoVariableString TourismIntoFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iTourism: %d, m_iFavor: %d", m_iTourism, m_iFavor);
    return text;
}
}

namespace GameCore::Player {
inline GreatWorkObjectTourismModifier::GreatWorkObjectTourismModifier()
    : m_eGreatWorkObjectType(GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE), m_iTourismMod(0), m_bNoTourism(false) {}
}
namespace GameCore::Player {
inline AutoVariableString GreatWorkObjectTourismModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("GreatWorkObject: %i, Tourism: %i", m_eGreatWorkObjectType, m_iTourismMod);
    return text;
}
}

namespace GameCore::Player {
inline PolicyFavor::PolicyFavor()
    : m_ePolicy(PolicyTypes(-1)), m_iFavorPerTurn(0) {}
}
namespace GameCore::Player {
inline AutoVariableString PolicyFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePolicy: %i, m_iFavorPerTurn: %i", m_ePolicy, m_iFavorPerTurn);
    return text;
}
}

namespace GameCore::Player {
inline BuildingFavor::BuildingFavor()
    : m_eBuilding(BuildingTypes(-1)), m_iFavorPerTurn(0) {}
}
namespace GameCore::Player {
inline AutoVariableString BuildingFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eBuilding: %i, m_iFavorPerTurn: %i", m_eBuilding, m_iFavorPerTurn);
    return text;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x203b960
inline GameCore::Player::Culture::CivicQueue & Culture::EditCivicQueue() {
    return m_kCivicQueue.edit();
}

// Linux XP2 RVA 0x2a80080
inline const GameCore::Player::Instance & Culture::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2869d60
inline int Culture::GetAllGreatWorksYieldReplacement() const {
    return m_iAllGreatWorksYieldModifier.get();
}

// Linux XP2 RVA 0x2869d70
inline int Culture::GetAllGreatWorksTourismReplacement() const { return m_iAllGreatWorksTourismModifier.get(); }

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "EASTL/algorithm.h"
#include "EASTL/sort.h"
namespace GameCore::Player {
inline const GameCore::Player::Culture::CivicQueue & Culture::GetCivicQueue() const {
    return m_kCivicQueue.get();
}
}
namespace GameCore::Player {
inline int Culture::GetStaycationers() const {
    return m_iStaycationers.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    return m_abDominantOver.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}
}
namespace GameCore::Player {
inline void Culture::SetCultureBombConvertsCity(bool bNewValue) {
    m_bCultureBombConvertsCity = bNewValue;
}
}
namespace GameCore::Player {
inline void Culture::ChangeFreeCivicBoostWonderEra(int iChange) {
    m_iFreeCivicBoostWonderEra.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Culture::SetAutoThemedBuilding(GameCore::BuildingTypes eBuilding) {
    m_eAutoThemedBuilding = eBuilding;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOtherGovernmentIntoleranceModifier(int iDelta) {
    m_iOtherGovernmentIntoleranceModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeReligiousTourismReduction(int iDelta) {
    m_iReligiousTourismReduction += iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeExtraTradeRouteTourismModifier(int iDelta) {
    m_iExtraTradeRouteTourismModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAllGreatWorksTourismReplacement(int iAmount) {
    m_iAllGreatWorksTourismModifier = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAllGreatWorksYieldReplacement(int iAmount) {
    m_iAllGreatWorksYieldModifier = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAutoThemedWondersWithXSlots(int iAmount) {
    m_iAutoThemedWondersWithXSlots = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAutoThemedBuildingsWithXSlots(int iAmount) {
    m_iAutoThemedBuildingsWithXSlots = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOverallTourismReduction(int iDelta) {
    m_iOverallTourismReduction += iDelta;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Culture::GetLifetimeCulture() const {
    return m_xLifetimeCulture.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsInAnarchy() const {
    return m_iAnarchyEndTurn.get() >= 0;
}
}
namespace GameCore::Player {
inline int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_iExtraTradeRouteTourismModifier.get();
}
}
namespace GameCore::Player {
inline bool Culture::CivicCompletedThisTurn() const {
    return m_bCivicCompletedThisTurn.get();
}
}
namespace GameCore::Player {
inline GameCore::CivicTypes Culture::GetCivicCompletedThisTurn() const {
    return m_eCivicCompletedThisTurn.get();
}
}
namespace GameCore::Player {
inline bool Culture::GovernmentChangeConsidered() const {
    return m_bGovernmentChangeConsidered;
}
}
namespace GameCore::Player {
inline GameCore::BuildingTypes Culture::GetAutoThemedBuilding() const {
    return m_eAutoThemedBuilding.get();
}
}
namespace GameCore::Player {
inline int Culture::GetAutoThemedWondersWithXSlots() const {
    return m_iAutoThemedWondersWithXSlots.get();
}
}
namespace GameCore::Player {
inline int Culture::GetAutoThemedBuildingsWithXSlots() const {
    return m_iAutoThemedBuildingsWithXSlots.get();
}
}
namespace GameCore::Player {
inline void Culture::SetTurnsUntilDominant(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_aiTurnsUntilDominant.edit()[static_cast<size_t>(ePlayer)] = iNewValue;
}
}
namespace GameCore::Player {
inline bool Culture::DoesCultureBombConvertsCity() const {
    return m_bCultureBombConvertsCity.get();
}
}
namespace GameCore::Player {
inline void Culture::SetAlwaysFullReligiousTourism(bool bNewValue) {
    m_bAlwaysFullReligiousTourism = static_cast<int>(bNewValue);
}
}
inline int GameCore::Player::Culture::GetAnarchyEndTurn() const { return m_iAnarchyEndTurn.get(); }
namespace GameCore::Player {
inline bool Culture::GetGovernmentUsageCount(GovernmentTypes eGovernment) const {
    return m_aiGovernmentUsageCount.get()[static_cast<int>(eGovernment)] != 0;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOtherGovernmentIntoleranceMultiplier(int iDelta) {
    const FixedPoint delta(iDelta);
    m_iOtherGovernmentIntoleranceMultiplier += delta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeTourismNationalParksModifier(int iModifier) {
    const FixedPoint delta(iModifier);
    m_xTourismNationalParksModifier += delta;
}
}

namespace GameCore::Player {
inline void Culture::ChangeCultureRateChange(FixedPoint xDelta) {
    SetCultureRateChange(GetCultureRateChange() + xDelta);
}
}

namespace GameCore::Player {
inline GameCore::Player::Instance & Culture::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline int Culture::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    return m_aiTurnsUntilDominant.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::SetLastTurnStaycationers(int iNewValue) {
    m_iLastTurnStaycationers = iNewValue;
}
}
namespace GameCore::Player {
inline void Culture::SetLastTurnTouristsTo(int iNewValue) {
    m_iLastTurnTouristsTo = iNewValue;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Culture::GetCultureRateChange() const {
    return m_xCultureRateChange.get();
}
}
namespace GameCore::Player {
inline int Culture::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}
}
namespace GameCore::Player {
inline int Culture::GetTurnAdopted() const {
    return m_iTurnAdopted.get();
}
}
namespace GameCore::Player {
inline void Culture::ChangeStaycationers(int iDelta) {
    m_iStaycationers += iDelta;
}
}
namespace GameCore::Player {
inline int Culture::GetReligiousTourismReduction() const {
    return m_iReligiousTourismReduction.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsAlwaysFullReligiousTourism() const {
    return m_bAlwaysFullReligiousTourism.get() != 0;
}
}
namespace GameCore::Player {
inline int Culture::GetOverallTourismReduction() const {
    return m_iOverallTourismReduction.get();
}
}
namespace GameCore::Player {
inline void Culture::SetDominantOver(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_abDominantOver.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}
}
namespace GameCore::Player {
inline int Culture::GetLastTurnStaycationers() const {
    return m_iLastTurnStaycationers.get();
}
}
namespace GameCore::Player {
inline int Culture::GetLastTurnTouristsTo() const {
    return m_iLastTurnTouristsTo.get();
}
}
namespace GameCore::Player {
inline int Culture::GetFreeCivicBoostWonderEra() const {
    return m_iFreeCivicBoostWonderEra.get();
}
}
namespace GameCore::Player {
inline int Culture::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    return m_aTouristsFrom.get()[static_cast<unsigned>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::EndAnarchy() {
    m_iAnarchyEndTurn = -1;
}
}

namespace GameCore::Player {
inline void Culture::RemoveCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}
}
namespace GameCore::Player {
inline void Culture::RemoveCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eImprovement == eImprovement && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}
}

namespace GameCore::Player {
inline int Culture::GetTurnsLeft(CivicTypes eCivic) const {
    return GetTurnsLeft(eCivic, GetCultureYield());
}
}
