#pragma once
namespace GameCore::Exports { class PlayerCulture; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerCulture::EventStream { class Entry; }
namespace GameCore { class HashID; }
namespace GameCore::Player { class GovernmentSlot; }
namespace Localization { class String; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Civic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Player {

class Culture {
    friend class ::GameCore::Exports::PlayerCulture;
public:
    struct Values;
private:
    using SlotArray = GameCore::PlayerCulture::Reflection::SlotArray;
    using SlotValueArray = GameCore::PlayerCulture::Reflection::SlotValueArray;
public:
    struct Values {
        using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;
        using FixedPointArray = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >;
        using GovernmentSlots = ::Types::Vector<GameCore::Player::GovernmentSlot, ::Types::LinearAlloc::Default<1, 0> >;
        GameCore::Cache::Player::Culture::Values::BoolArray m_abHasCivic;
        GameCore::Cache::Player::Culture::Values::BoolArray m_abCivicRevealed;
        GameCore::Cache::Player::Culture::Values::BoolArray m_abBoostTriggered;
        GameCore::Cache::Player::Culture::Values::BoolArray m_abCanTriggerBoost;
        GameCore::Cache::Player::Culture::Values::FixedPointArray m_axCulturalProgress;
        GameAttribute m_CultureYield;
        GameCore::Analysis::Civic::CivicPath m_kCivicsQueue;
        GameCore::Cache::Player::Culture::Values::GovernmentSlots m_aActivePolicies;
        GameCore::PlayerCulture::Reflection::Variants1 m_Variants;
    };
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::Culture::Values m_kValues;
    std::vector<int, std::allocator<int> > m_TurnsLeftForCivic;
public:
    // XP2 declaration 0x27ca080
    Culture(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ca0b0
    ~Culture();
    // XP2 declaration 0x27ca0d0
    void Initialize(const GameCore::Player::Culture * pkCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x27ca140
    void Uninitialize();
    // XP2 declaration 0x27ca0e0
    void Update(const GameCore::Player::Culture * pkCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ca470
    void Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27ca580
    GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x27ca5a0
    std::string GetCultureYieldToolTip() const;
    // XP2 declaration 0x27ca5c0
    GameCore::FixedPoint GetLifetimeCulture() const;
    // XP2 declaration 0x27ca5e0
    int GetStaycationers() const;
    // XP2 declaration 0x27ca5f0
    int GetTouristsTo() const;
    // XP2 declaration 0x27ca600
    int GetTouristsFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca630
    Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca670
    int GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca6a0
    int GetTurnsUntilVictory() const;
    // XP2 declaration 0x27ca6d0
    int GetCurrentGovernment() const;
    // XP2 declaration 0x27ca6e0
    bool IsInAnarchy() const;
    // XP2 declaration 0x27ca6f0
    int GetNumPolicySlots() const;
    // XP2 declaration 0x27ca700
    int GetNumPolicySlotsOpen() const;
    // XP2 declaration 0x27ca710
    int GetNumPoliciesUnlocked() const;
    // XP2 declaration 0x27ca8e0
    GameCore::GovernmentSlotTypes GetSlotType(int iSlotIndex) const;
    // XP2 declaration 0x27ca920
    GameCore::PolicyTypes GetSlotPolicy(int iSlotIndex) const;
    // XP2 declaration 0x27ca720
    bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca780
    bool CanPolicyBeSlotted(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca7f0
    bool IsPolicyObsolete(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca840
    bool IsPolicyActive(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca890
    bool IsPolicyBanned(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca960
    bool RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const;
    // XP2 declaration 0x27caa70
    bool RequestClearSlot(int iSlotIndex) const;
    // XP2 declaration 0x27ca9f0
    bool RequestPolicyChanges(const GameCore::Cache::Player::Culture::SlotArray & kClear, const GameCore::Cache::Player::Culture::SlotValueArray & kAdd) const;
    // XP2 declaration 0x27caaf0
    int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27cab40
    bool CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const;
    // XP2 declaration 0x27cac80
    bool CanChangeGovernment(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x27cacd0
    bool CanChangeGovernmentAtAll() const;
    // XP2 declaration 0x27cad00
    bool RequestChangeGovernment(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x27cab90
    bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x27cabf0
    int GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x27cac20
    int GetAnarchyEndTurn() const;
    // XP2 declaration 0x27cac50
    int GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27cada0
    int GetProgressingCivic() const;
    // XP2 declaration 0x27a1050
    int GetTurnsLeft() const;
    // XP2 declaration 0x27cadb0
    int GetTurnsLeft(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a1470
    GameCore::FixedPoint GetCulturalProgress(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a1070
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a18b0
    bool IsCivicRevealed(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27cade0
    int GetCultureCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27cae20
    bool CanProgress(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a1530
    bool CanTriggerBoost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a15e0
    bool HasBoostBeenTriggered(GameCore::TechTypes eCivic) const;
    // XP2 declaration 0x27cae50
    bool CivicCompletedThisTurn() const;
    // XP2 declaration 0x27cae80
    GameCore::CivicTypes GetCivicCompletedThisTurn() const;
    // XP2 declaration 0x27caeb0
    bool CivicUnlocksGovernment(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27caee0
    bool PolicyChangeMade() const;
    // XP2 declaration 0x27caf10
    bool GovernmentChangeMade() const;
    // XP2 declaration 0x27caf40
    int GetCostToUnlockPolicies() const;
    // XP2 declaration 0x27caf70
    bool GovernmentChangeConsidered() const;
    // XP2 declaration 0x27cafa0
    void SetGovernmentChangeConsidered(bool bNewValue);
    // XP2 declaration 0x27cafd0
    int GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27caff0
    int GetIncrementingBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb000
    int GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb010
    int GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb020
    int GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27a12e0
    int GetExtraTradeRouteTourismModifier() const;
    // XP2 declaration 0x27cb030
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x27cb040
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x27cb050
    int GetTouristsAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb080
    Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb0c0
    int GetTourismAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb0f0
    bool IsDominantOver(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cb120
    GameCore::BuildingTypes GetAutoThemedBuilding() const;
    // XP2 declaration 0x27cb150
    bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27a10b0
    const GameCore::Analysis::Civic::CivicPath & GetResearchQueue() const;
    // XP2 declaration 0x27cb180
    void GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList);
    // XP2 declaration 0x27ca4d0
    static void Fill(const GameCore::Player::Culture * pkCulture, GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27ca1f0
    static void Fill(const GameCore::Player::Culture * pkCulture, GameCore::Cache::Player::Culture::Values & kValues);
    // XP2 declaration 0x27ca150
    static void Check(const GameCore::Player::Culture * pkCulture, const GameCore::Cache::Player::Culture::Values & kValues);
    // XP2 declaration 0x27ca3f0
    static void GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::vector<int, std::allocator<int> > & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield);
};

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
namespace GameCore::Cache::Player {
inline int Culture::GetTurnsLeft() const {
    return m_kValues.m_Variants.m_iTurnsLeft;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::HasCivic(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    return static_cast<unsigned>(index) < m_kValues.m_abHasCivic.size() ? m_kValues.m_abHasCivic[index] : false;
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Analysis::Civic::CivicPath & Culture::GetResearchQueue() const {
    return m_kValues.m_kCivicsQueue;
}
}
namespace GameCore::Cache::Player {
inline int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_kValues.m_Variants.m_iExtraTradeRouteTourismModifier;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::CanTriggerBoost(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    if (static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size())
        return m_kValues.m_abCanTriggerBoost[index];
    return false;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::HasBoostBeenTriggered(GameCore::TechTypes civic) const {
    const int index = static_cast<int>(civic);
    return static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size() ? m_kValues.m_abBoostTriggered[index] : false;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::IsCivicRevealed(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    return static_cast<unsigned>(index) < m_kValues.m_abCivicRevealed.size() ? m_kValues.m_abCivicRevealed[index] : false;
}
}
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Culture::GetCulturalProgress(GameCore::CivicTypes eCivic) const {
    const int index = static_cast<int>(eCivic);
    if (static_cast<unsigned>(index) < m_kValues.m_axCulturalProgress.size()) return m_kValues.m_axCulturalProgress[index];
    return FixedPointT<8>{-1};
}
}
