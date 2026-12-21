#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a80080
const GameCore::Player::Instance & Culture::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2a80c00
GameCore::Player::Instance & Culture::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/TourismLocation.hpp"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Localization/String.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include <algorithm>

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "EASTL/algorithm.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a75ba0
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x2a75bb0
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2a71590
Culture::~Culture() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2036530
const GameCore::Player::Culture::CivicQueue & Culture::GetCivicQueue() const {
    return m_kCivicQueue.get();
}

// Linux XP2 RVA 0x203b960
GameCore::Player::Culture::CivicQueue & Culture::EditCivicQueue() {
    return m_kCivicQueue.edit();
}

// Linux XP2 RVA 0x203f060
int Culture::GetStaycationers() const {
    return m_iStaycationers.get();
}

// Linux XP2 RVA 0x20de340
bool Culture::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    return m_abDominantOver.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2420870
void Culture::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}

// Linux XP2 RVA 0x2420a90
void Culture::SetCultureBombConvertsCity(bool bNewValue) {
    m_bCultureBombConvertsCity = bNewValue;
}

// Linux XP2 RVA 0x24211f0
void Culture::ChangeFreeCivicBoostWonderEra(int iChange) {
    m_iFreeCivicBoostWonderEra.edit() += iChange;
}

// Linux XP2 RVA 0x2421570
void Culture::SetAutoThemedBuilding(GameCore::BuildingTypes eBuilding) {
    m_eAutoThemedBuilding = eBuilding;
}

// Linux XP2 RVA 0x2421810
void Culture::ChangeOtherGovernmentIntoleranceModifier(int iDelta) {
    m_iOtherGovernmentIntoleranceModifier = m_iOtherGovernmentIntoleranceModifier.get() + iDelta;
}

// Linux XP2 RVA 0x2421950
void Culture::ChangeReligiousTourismReduction(int iDelta) {
    m_iReligiousTourismReduction = m_iReligiousTourismReduction.get() + iDelta;
}

// Linux XP2 RVA 0x2421b70
void Culture::ChangeExtraTradeRouteTourismModifier(int iDelta) {
    m_iExtraTradeRouteTourismModifier = m_iExtraTradeRouteTourismModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242ae70
void Culture::ChangeAllGreatWorksTourismReplacement(int iAmount) {
    m_iAllGreatWorksTourismModifier = iAmount;
}

// Linux XP2 RVA 0x242aea0
void Culture::ChangeAllGreatWorksYieldReplacement(int iAmount) {
    m_iAllGreatWorksYieldModifier = iAmount;
}

// Linux XP2 RVA 0x242b050
void Culture::ChangeAutoThemedWondersWithXSlots(int iAmount) {
    m_iAutoThemedWondersWithXSlots = iAmount;
}

// Linux XP2 RVA 0x242b070
void Culture::ChangeAutoThemedBuildingsWithXSlots(int iAmount) {
    m_iAutoThemedBuildingsWithXSlots = iAmount;
}

// Linux XP2 RVA 0x242c550
void Culture::ChangeOverallTourismReduction(int iDelta) {
    m_iOverallTourismReduction = m_iOverallTourismReduction.get() + iDelta;
}

// Linux XP2 RVA 0x27cb400
GameCore::FixedPoint Culture::GetLifetimeCulture() const {
    return m_xLifetimeCulture.get();
}

// Linux XP2 RVA 0x27cb420
bool Culture::IsInAnarchy() const {
    return m_iAnarchyEndTurn.get() >= 0;
}

// Linux XP2 RVA 0x27cb430
int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_iExtraTradeRouteTourismModifier.get();
}

// Linux XP2 RVA 0x27cb540
int Culture::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    return m_aiTurnsUntilDominant.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x27cb5b0
bool Culture::CivicCompletedThisTurn() const {
    return m_bCivicCompletedThisTurn.get();
}

// Linux XP2 RVA 0x27cb5c0
GameCore::CivicTypes Culture::GetCivicCompletedThisTurn() const {
    return m_eCivicCompletedThisTurn.get();
}

// Linux XP2 RVA 0x27cb5d0
bool Culture::GovernmentChangeConsidered() const {
    return m_bGovernmentChangeConsidered;
}

// Linux XP2 RVA 0x27cb5e0
GameCore::BuildingTypes Culture::GetAutoThemedBuilding() const {
    return m_eAutoThemedBuilding.get();
}

// Linux XP2 RVA 0x2869c00
int Culture::GetAutoThemedWondersWithXSlots() const {
    return m_iAutoThemedWondersWithXSlots.get();
}

// Linux XP2 RVA 0x2869c10
int Culture::GetAutoThemedBuildingsWithXSlots() const {
    return m_iAutoThemedBuildingsWithXSlots.get();
}

// Linux XP2 RVA 0x2869d60
int Culture::GetAllGreatWorksYieldReplacement() const {
    return m_iAllGreatWorksYieldModifier.get();
}

// Linux XP2 RVA 0x2a71e00
void Culture::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2a79430
void Culture::ChangeTourismModifier(int iDelta) {
    m_iTourismModifier = m_iTourismModifier.get() + iDelta;
}

// Linux XP2 RVA 0x2a7c610
GameCore::FixedPoint Culture::GetOtherGovernmentIntoleranceMultiplier() const {
    return m_iOtherGovernmentIntoleranceMultiplier.get();
}

// Linux XP2 RVA 0x2a803d0
void Culture::SetLastTurnStaycationers(int iNewValue) {
    m_iLastTurnStaycationers = iNewValue;
}

// Linux XP2 RVA 0x2a80410
void Culture::SetLastTurnTouristsTo(int iNewValue) {
    m_iLastTurnTouristsTo = iNewValue;
}

// Linux XP2 RVA 0x2a804e0
GameCore::FixedPoint Culture::GetCultureRateChange() const {
    return m_xCultureRateChange.get();
}

// Linux XP2 RVA 0x2a81170
int Culture::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}

// Linux XP2 RVA 0x2a812e0
int Culture::GetTurnAdopted() const {
    return m_iTurnAdopted.get();
}

// Linux XP2 RVA 0x2a81400
void Culture::ChangeStaycationers(int iDelta) {
    m_iStaycationers = m_iStaycationers.get() + iDelta;
}

// Linux XP2 RVA 0x2a81420
int Culture::GetReligiousTourismReduction() const {
    return m_iReligiousTourismReduction.get();
}

// Linux XP2 RVA 0x2a81430
bool Culture::IsAlwaysFullReligiousTourism() const {
    return m_bAlwaysFullReligiousTourism.get() != 0;
}

// Linux XP2 RVA 0x2a814a0
int Culture::GetOverallTourismReduction() const {
    return m_iOverallTourismReduction.get();
}

// Linux XP2 RVA 0x2a814b0
void Culture::SetTurnsUntilDominant(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_aiTurnsUntilDominant.edit()[static_cast<size_t>(ePlayer)] = iNewValue;
}

// Linux XP2 RVA 0x2a814e0
void Culture::SetDominantOver(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_abDominantOver.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}

// Linux XP2 RVA 0x2a81510
int Culture::GetLastTurnStaycationers() const {
    return m_iLastTurnStaycationers.get();
}

// Linux XP2 RVA 0x2a81520
int Culture::GetLastTurnTouristsTo() const {
    return m_iLastTurnTouristsTo.get();
}

// Linux XP2 RVA 0x2a81530
int Culture::GetFreeCivicBoostWonderEra() const {
    return m_iFreeCivicBoostWonderEra.get();
}

// Linux XP2 RVA 0x2be5b40
bool Culture::DoesCultureBombConvertsCity() const {
    return m_bCultureBombConvertsCity.get();
}

// Linux XP2 RVA 0x2421540
void Culture::SetAlwaysFullReligiousTourism(bool bNewValue) {
    m_bAlwaysFullReligiousTourism = static_cast<int>(bNewValue);
}

// Linux XP2 RVA 0x27cb520
int Culture::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    return m_aTouristsFrom.get()[static_cast<unsigned>(ePlayer)];
}

// Linux XP2 RVA 0x2a736c0
void Culture::DoEndTurn() {
    m_bCivicCompletedThisTurn = false;
}

// Linux XP2 RVA 0x2a73c40
int Culture::GetTurnsLeftOnCurrentCivic() const {
    const auto civic = GetProgressingCivic();
    return civic == CivicTypes::NO_CIVIC ? -1 : GetTurnsLeft(civic);
}

// Linux XP2 RVA 0x2a73d00
int Culture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    const auto index = Types::GetIndex(eCivic);
    return Game::Culture::Get().GetCivicCost(index, false);
}

// Linux XP2 RVA 0x2a79410
int Culture::GetTourismModifier() const {
    const int modifier = m_iTourismModifier.get();
    return modifier < -100 ? -100 : modifier;
}

// Linux XP2 RVA 0x2a803f0
void Culture::EndAnarchy() {
    m_iAnarchyEndTurn = -1;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a743e0
GameCore::GovernmentTypes GameCore::Player::Culture::GetCurrentGovernment() const { return m_eCurrentGovernment.get(); }

// Linux XP2 RVA 0x27cb5a0
int GameCore::Player::Culture::GetAnarchyEndTurn() const { return m_iAnarchyEndTurn.get(); }

// Linux XP2 RVA 0x2a75f10
int GameCore::Player::Culture::GetEnactPolicyCost(GameCore::PolicyTypes) const { return 0; }

// Linux XP2 RVA 0x2869d70
int GameCore::Player::Culture::GetAllGreatWorksTourismReplacement() const { return m_iAllGreatWorksTourismModifier.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2a73530
bool Culture::IsPolicyActive(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyIsInPlace.get().size() && m_abPolicyIsInPlace.get()[index];
}

// Linux XP2 RVA 0x2a76080
bool Culture::IsPolicyBanned(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyBanned.get().size() && m_abPolicyBanned.get()[index];
}

// Linux XP2 RVA 0x2a76320
bool Culture::HasPolicyBeenEnacted(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size() && m_abPolicyHasBeenEnacted.get()[index];
}

// Linux XP2 RVA 0x2036610
int Culture::GetTurnsLeft(CivicTypes eCivic) const {
    return GetTurnsLeft(eCivic, GetCultureYield());
}

// Linux XP2 RVA 0x21d5ae0
bool Culture::GetGovernmentUsageCount(GovernmentTypes eGovernment) const {
    return m_aiGovernmentUsageCount.get()[static_cast<int>(eGovernment)] != 0;
}

// Linux XP2 RVA 0x24217c0
void Culture::ChangeOtherGovernmentIntoleranceMultiplier(int iDelta) {
    const FixedPoint delta(iDelta);
    m_iOtherGovernmentIntoleranceMultiplier = m_iOtherGovernmentIntoleranceMultiplier.get() + delta;
}

// Linux XP2 RVA 0x2428da0
void Culture::ChangeTourismNationalParksModifier(int iModifier) {
    const FixedPoint delta(iModifier);
    m_xTourismNationalParksModifier = m_xTourismNationalParksModifier.get() + delta;
}

// Linux XP2 RVA 0x2a723d0
FixedPoint Culture::GetCultureYield() const {
    return CalculateCultureYield(false).Value();
}

// Linux XP2 RVA 0x2a72420
CivicTypes Culture::GetProgressingCivic() const {
    const auto& queue = m_kCivicQueue.get();
    return queue.IsEmpty() ? CivicTypes(-1) : *queue.Front();
}

// Linux XP2 RVA 0x2a73680
void Culture::SetPolicyActive(PolicyTypes ePolicy, bool active) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyIsInPlace.get().size()) m_abPolicyIsInPlace.edit()[index] = active;
}

// Linux XP2 RVA 0x2a73c00
bool Culture::IsProgressingCivic(CivicTypes eCivic) const {
    const auto& queue = m_kCivicQueue.get();
    return !queue.IsEmpty() && *queue.Front() == eCivic;
}

// Linux XP2 RVA 0x2a73c60
int Culture::GetTurnsLeft(CivicTypes eCivic, FixedPoint xScrollsPerTurn) const {
    if (eCivic == CivicTypes(-1)) return -1;
    const int cost = GetCultureCost(eCivic);
    FixedPoint progress = GetCulturalProgress(eCivic);
    progress = progress + m_xCulturalOverflow.get();
    return Utilities::ComputeTurnsLeft(cost, progress, xScrollsPerTurn);
}

// Linux XP2 RVA 0x2a743f0
bool Culture::CanChangeGovernment(GovernmentTypes eGovernment) const {
    return Definitions::GetGovernmentDefinitions().At(static_cast<uint>(eGovernment)) &&
           GetCurrentGovernment() != eGovernment && IsGovernmentUnlocked(eGovernment);
}

// Linux XP2 RVA 0x2a74440
bool Culture::IsGovernmentUnlocked(GovernmentTypes eGovernment) const {
    if (HasGovernment(eGovernment)) return true;
    const auto* government = Definitions::GetGovernmentDefinitions().At(static_cast<uint>(eGovernment));
    const auto* civic = government->GetPrereqCivicReference();
    return !civic || HasCivic(CivicTypes(civic->GetCollectionIndex()));
}

// Linux XP2 RVA 0x2a74490
bool Culture::CanChangeGovernmentAtAll() const {
    int any = 0;
    for (const auto* government : Definitions::GetGovernmentDefinitions()) {
        any += CanChangeGovernment(GovernmentTypes(government->GetCollectionIndex()));
    }
    return any != 0;
}

// Linux XP2 RVA 0x2a74880
void Culture::SetPolicyChangeMade(bool bNewValue) {
    auto * game = Context::Globals::GetGame();
    if (bNewValue) m_iTurnLastPolicyChange = game->GetCurrentGameTurn();
    else m_iTurnLastPolicyChange = -1;
}

// Linux XP2 RVA 0x2a748d0
int Culture::GetAnarchyTurns(GovernmentTypes eGovernment) const {
    const uint useCount = GetGovernmentUsageCount(eGovernment);
    if (!useCount) return 0;
    return static_cast<int>(Context::Globals::GetParameters()->GOVERNMENT_BASE_ANARCHY_TURNS() + useCount);
}

// Linux XP2 RVA 0x2a74900
void Culture::PlaceInAnarchy(int iDuration) {
    m_iAnarchyEndTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_iAnarchyEndTurn = static_cast<int>(static_cast<uint>(m_iAnarchyEndTurn.get()) + iDuration);
}

// Linux XP2 RVA 0x2a74de0
int Culture::GetNumPolicySlotsOpen() const {
    if (!GetNumPolicySlots()) return 0;
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) count += slot.m_ePolicyType == PolicyTypes(-1);
    return count;
}

// Linux XP2 RVA 0x2a750f0
void Culture::SetGovernmentChangeConsidered(bool bNewValue) {
    if (m_bGovernmentChangeConsidered == bNewValue) return;
    m_bGovernmentChangeConsidered = bNewValue;
    if (bNewValue) Processor::UpdateEndTurnBlockingState(EditPlayer());
}

// Linux XP2 RVA 0x2a75120
int Culture::GetNumPolicySlots() const {
    return GetCurrentGovernment() == GovernmentTypes(-1) ? 0 : static_cast<int>(m_aActivePolicies.get().size());
}

// Linux XP2 RVA 0x2a75150
int Culture::GetNumPolicySlotsSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    if (GetCurrentGovernment() == GovernmentTypes(-1)) return 0;
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) count += slot.m_eSlotType == eGovernmentSlot;
    return count;
}

// Linux XP2 RVA 0x2a751b0
void Culture::SetModifiedPolicySlot(GovernmentSlotTypes eGovSlot, bool bAddSlot) {
    GovernmentSlot slot;
    slot.m_eSlotType = eGovSlot;
    slot.m_ePolicyType = PolicyTypes(-1);
    if (bAddSlot) m_aModifiedSlots.edit().push_back(slot);
    else m_aModifiedRemovedSlots.edit().push_back(slot);
    StorePreviousGovernmentPolicies();
    ClearPolicies(GovernmentSlotTypes(-1));
    BuildSlots(m_eCurrentGovernment.get());
    SetPolicyChangeMade(false);
    SetCivicCompletedThisTurn(true);
}

// Linux XP2 RVA 0x2a75290
void Culture::RemoveModifiedPolicySlot(GovernmentSlotTypes eGovSlot, bool bAddSlot) {
    if (eGovSlot == GovernmentSlotTypes(-1)) return;
    if (bAddSlot) {
        for (auto it = m_aModifiedSlots.edit().begin(); it != m_aModifiedSlots.edit().end(); ++it) {
            if (it->m_eSlotType == eGovSlot) {
                m_aModifiedSlots.edit().erase(it);
                break;
            }
        }
    } else {
        for (auto it = m_aModifiedRemovedSlots.edit().begin(); it != m_aModifiedRemovedSlots.edit().end(); ++it) {
            if (it->m_eSlotType == eGovSlot) {
                m_aModifiedRemovedSlots.edit().erase(it);
                break;
            }
        }
    }
    ClearPolicies(eGovSlot);
    SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a75370
void Culture::SetReplacedPolicySlot(GovernmentSlotTypes eReplacedSlot, GovernmentSlotTypes eAddedSlot, bool bReplacesAll) {
    GovernmentSlotReplacement replacement;
    replacement.m_eReplacedSlotType = eReplacedSlot;
    replacement.m_eAddedSlotType = eAddedSlot;
    replacement.m_bReplacesAll = bReplacesAll;
    m_aReplacedSlots.edit().push_back(replacement);
    ClearPolicies(GovernmentSlotTypes(-1));
    if (m_eCurrentGovernment != GovernmentTypes(-1)) SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a753e0
void Culture::RemoveReplacedPolicySlot(GovernmentSlotTypes eReplacedSlot, GovernmentSlotTypes eAddedSlot) {
    if (eReplacedSlot == GovernmentSlotTypes(-1) || eAddedSlot == GovernmentSlotTypes(-1)) return;
    ClearPolicies(GovernmentSlotTypes(-1));
    for (auto it = m_aReplacedSlots.edit().begin(); it != m_aReplacedSlots.edit().end();) {
        if (it->m_eReplacedSlotType == eReplacedSlot && it->m_eAddedSlotType == eAddedSlot) it = m_aReplacedSlots.edit().erase(it);
        else ++it;
    }
    if (m_eCurrentGovernment != GovernmentTypes(-1)) SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a756f0
int Culture::GetNumPoliciesUnlockedOfType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    const auto& policies = Definitions::GetPolicyDefinitions();
    auto it = policies.begin();
    const auto end = policies.end();
    for (; it != end; ++it) {
        if (!IsPolicyUnlocked(PolicyTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->GetSlotReference() &&
            GovernmentSlotTypes((*it)->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a75b20
bool Culture::HasPolicy(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return index >= 0 && index < static_cast<int>(Definitions::GetPolicyDefinitions().size()) && m_abPolicyUnlocked.get()[index];
}

// Linux XP2 RVA 0x2a75b60
bool Culture::HasGovernment(GovernmentTypes eGovernment) const {
    const int index = static_cast<int>(eGovernment);
    return index >= 0 && index < static_cast<int>(Definitions::GetGovernmentDefinitions().size()) && m_abGovernmentUnlocked.get()[index];
}

// Linux XP2 RVA 0x2a75bc0
void Culture::UnlockPolicy(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (!HasPolicy(ePolicy) && Definitions::GetPolicyDefinitions().At(static_cast<uint>(index))) m_abPolicyUnlocked.edit()[index] = true;
}

// Linux XP2 RVA 0x2a75c10
void Culture::LockPolicy(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (HasPolicy(ePolicy) && Definitions::GetPolicyDefinitions().At(static_cast<uint>(index))) m_abPolicyUnlocked.edit()[index] = false;
}

// Linux XP2 RVA 0x2a75c60
void Culture::UnlockGovernment(GovernmentTypes eGovernment) {
    const int index = static_cast<int>(eGovernment);
    if (!IsGovernmentUnlocked(eGovernment) && Definitions::GetGovernmentDefinitions().At(static_cast<uint>(index))) {
        m_abGovernmentUnlocked.edit()[index] = true;
    }
}

// Linux XP2 RVA 0x2a75dd0
int Culture::GetNumPoliciesUnlocked() const {
    int count = 0;
    for (const auto* policy : Definitions::GetPolicyDefinitions()) {
        count += IsPolicyUnlocked(PolicyTypes(policy->GetCollectionIndex()));
    }
    return count;
}

// Linux XP2 RVA 0x2a75e30
int Culture::GetNumPoliciesEnacted() const {
    int count = 0;
    const auto& enacted = m_abPolicyHasBeenEnacted.get();
    for (auto it = enacted.begin(); it != enacted.end(); ++it) count += *it;
    return count;
}

// Linux XP2 RVA 0x2a75e80
int Culture::GetNumPoliciesEnactedSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) {
        if (slot.m_ePolicyType == PolicyTypes(-1)) continue;
        const auto* policy = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(slot.m_ePolicyType));
        if (policy && GovernmentSlotTypes(policy->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a75f20
PolicyTypes Culture::GetSlotPolicy(int iSlotIndex) const {
    const auto& slots = m_aActivePolicies.get();
    return static_cast<uint>(iSlotIndex) < slots.size() ? slots[iSlotIndex].m_ePolicyType : PolicyTypes(-1);
}

// Linux XP2 RVA 0x2a75f60
GovernmentSlotTypes Culture::GetSlotType(int iSlotIndex) const {
    const auto& slots = m_aActivePolicies.get();
    return static_cast<uint>(iSlotIndex) < slots.size() ? slots[iSlotIndex].m_eSlotType : GovernmentSlotTypes(-1);
}

// Linux XP2 RVA 0x2a761f0
void Culture::SetPolicyEnacted(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size()) m_abPolicyHasBeenEnacted.edit()[index] = true;
}

// Linux XP2 RVA 0x2a774c0
bool Culture::ChangeCurrentCulturalProgress(FixedPoint xChange) {
    return ChangeCulturalProgress(GetProgressingCivic(), xChange);
}

// Linux XP2 RVA 0x2a77500
int Culture::GetPercentCompleteAllCivics() const {
    const auto& culture = Game::Culture::Get();
    const auto total = culture.GetNumCivics();
    if (!total) return 100;
    uint owned = 0;
    for (auto civic : culture) owned += HasCivic(civic);
    if (owned > total) return 100;
    return static_cast<int>(owned * 100) / static_cast<int>(total);
}

// Linux XP2 RVA 0x2a77590
int Culture::GetNumCivicsCompleted(bool bIncludeRepeatedCivics) const {
    uint count = 0;
    const auto& civics = Definitions::GetCivicDefinitions();
    for (auto it = civics.begin(); it != civics.end(); ++it) {
        const auto* civic = *it;
        count += HasCivic(CivicTypes(civic->GetCollectionIndex()));
    }
    if (bIncludeRepeatedCivics) count += m_iNumCivicsRepeated.get();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2a776e0
void Culture::ReverseBoost(CivicTypes eCivic) {
    const auto index = Types::GetIndex(eCivic);
    m_abBoostTriggered.edit()[static_cast<int>(index)] = false;
    SetCulturalProgress(CivicTypes(index), FixedPoint(0));
}

// Linux XP2 RVA 0x2a78350
bool Culture::HasFeaturesModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature && GetPlayer().GetCulture().HasCivic(entry.m_eCivic)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a783c0
CivicTypes Culture::FindFeatureModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature) return entry.m_eCivic;
    }
    return CivicTypes(-1);
}

// Linux XP2 RVA 0x2a78410
void Culture::SetFeatureModifiedUnlock(FeatureTypes eFeature, CivicTypes eCivic) {
    FeatureUnlock entry;
    entry.m_eFeature = eFeature;
    entry.m_eCivic = eCivic;
    m_aUnlockFeatures.edit().push_back(entry);
}

// Linux XP2 RVA 0x2a78460
bool Culture::CivicUnlocksGovernment(CivicTypes eCivic) const {
    const auto& governments = Definitions::GetGovernmentDefinitions();
    auto it = governments.begin();
    const auto end = governments.end();
    for (; it != end; ++it) {
        if ((*it)->GetPrereqCivicReference() &&
            CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()) == eCivic) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a784d0
bool Culture::PolicyChangeMade() const {
    return Context::Globals::GetGame()->GetCurrentGameTurn() == m_iTurnLastPolicyChange.get();
}

// Linux XP2 RVA 0x2a784f0
bool Culture::GovernmentChangeMade() const {
    return Context::Globals::GetGame()->GetCurrentGameTurn() == GetTurnAdopted();
}

// Linux XP2 RVA 0x2a790d0
void Culture::ChangeTourismOn(PlayerTypes ePlayer, FixedPoint xValue) {
    const int index = static_cast<int>(ePlayer);
    if (static_cast<uint>(index) < 22) m_axTourismOn.edit()[index] = m_axTourismOn.get()[index] + xValue;
}

// Linux XP2 RVA 0x2a79450
FixedPoint Culture::GetTourismOn(PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (static_cast<uint>(index) >= 64) return FixedPoint(0);
    if (index < 22) return m_axTourismOn.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2a79490
void Culture::OnPlayerEraChanged(Instance * player, EraTypes eraType) {
    if (player->GetID() == GetPlayer().GetID()) {
        const int count = m_iNumRandomCivicBoostsOnNewEra.get();
        if (count > 0) GrantRandomBoostsByEra(count, eraType, eraType);
    }
}

// Linux XP2 RVA 0x2a79a80
FixedPoint Culture::GetTourismNationalParksModifier() const {
    FixedPoint result(1);
    const auto* modifier = &m_xTourismNationalParksModifier.get();
    if (*modifier > FixedPoint(0)) result = result * (FixedPoint(100) + *modifier) / FixedPoint(100);
    return result;
}

// Linux XP2 RVA 0x2a7c070
bool Culture::HasSlotForGreatWork(GreatWorkListIndex iIndex, CityID * pCityId, BuildingTypes * pBuilding) const {
    const auto& cities = GetPlayer().GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        if (it->GetBuildings().CanAddGreatWork(iIndex, pBuilding)) {
            if (pCityId) *pCityId = it->GetComponentID();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7c4f0
bool Culture::ReceiveGreatWork(GreatWorkListIndex iIndex) {
    auto& cities = EditPlayer().EditCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        auto& buildings = it->EditBuildings();
        if (buildings.CanAddGreatWork(iIndex, nullptr)) {
            buildings.AddGreatWork(iIndex);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7c5c0
void Culture::GetGreatWorksInCity(uint cityID, Culture::GreatWorkList & kList) const {
    const auto* city = GetPlayer().GetCities().Find(cityID);
    if (city) city->GetBuildings().GetGreatWorks(kList, GreatWorkObjectTypes(-1));
}

// Linux XP2 RVA 0x2a7c630
int Culture::GetOtherGovernmentIntoleranceModifier(GovernmentTypes GovA, GovernmentTypes GovB) const {
    if (GovA == GovB) return 0;
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    const auto slots = definitions.At(static_cast<uint>(GovA))->GetGovernmentSlotsReference().GetCount();
    return slots == definitions.At(static_cast<uint>(GovB))->GetGovernmentSlotsReference().GetCount()
        ? m_iOtherGovernmentIntoleranceModifier.get() : 0;
}

// Linux XP2 RVA 0x2a7c6a0
void Culture::AddTourismIntoFavor(int iTourism, int iFavor) {
    TourismIntoFavor entry;
    entry.m_iTourism = iTourism;
    entry.m_iFavor = iFavor;
    m_aTourismIntoFavor.edit().push_back(entry);
}

// Linux XP2 RVA 0x2a7c6f0
void Culture::RemoveTourismIntoFavor(int iTourism, int iFavor) {
    auto entries = m_aTourismIntoFavor.get();
    m_aTourismIntoFavor.edit().clear();
    for (const auto& entry : entries) {
        if (entry.m_iTourism != iTourism || entry.m_iFavor != iFavor) m_aTourismIntoFavor.edit().push_back(entry);
    }
}

// Linux XP2 RVA 0x2a7c9a0
int Culture::CalcFavorPerTurnFromCurrentPolicies() const {
    int total = 0;
    const auto& slots = m_aActivePolicies.get();
    for (int i = 0; i < static_cast<int>(slots.size()); ++i) {
        total += GetFavorPerTurnFromPolicy(slots[i].m_ePolicyType);
    }
    return total;
}

// Linux XP2 RVA 0x2b35540
void Culture::ChangeCultureRateChange(FixedPoint xDelta) {
    SetCultureRateChange(GetCultureRateChange() + xDelta);
}

// Linux XP2 RVA 0x2a73d20
FixedPoint Culture::GetCulturalProgress(CivicTypes eCivic) const {
    const auto& values = m_axCulturalProgress.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return FixedPoint(0);
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a73e70
bool Culture::HasCivic(CivicTypes eCivic) const {
    const auto& values = m_abHasCivic.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return false;
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a76710
bool Culture::HasBoostBeenTriggered(CivicTypes eCivic) const {
    const auto& values = m_abBoostTriggered.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return false;
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a78750
void Culture::AddCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eBuilding = eBuilding;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

// Linux XP2 RVA 0x2a78840
void Culture::RemoveCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a78a20
bool Culture::IsCultureBombTrigger(BuildingTypes eBuilding, bool * bCapturesOwnedTiles) const {
    bool found = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eBuilding != eBuilding) continue;
        if (!bCapturesOwnedTiles) return true;
        if (row.m_bCapturesOwnedTerritory) {
            *bCapturesOwnedTiles = true;
            return true;
        }
        found = true;
    }
    if (found) *bCapturesOwnedTiles = false;
    return found;
}

// Linux XP2 RVA 0x2a787a0
void Culture::AddCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eDistrict = eDistrict;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

// Linux XP2 RVA 0x2a788e0
void Culture::RemoveCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eDistrict == eDistrict && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a78aa0
bool Culture::IsCultureBombTrigger(DistrictTypes eDistrict, bool * bCapturesOwnedTiles) const {
    bool found = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (m_pPlayer->GetDistricts().GetBuildDistrict(row.m_eDistrict) != eDistrict) continue;
        if (!bCapturesOwnedTiles) return true;
        if (row.m_bCapturesOwnedTerritory) {
            *bCapturesOwnedTiles = true;
            return true;
        }
        found = true;
    }
    if (found) *bCapturesOwnedTiles = false;
    return found;
}

// Linux XP2 RVA 0x2a787f0
void Culture::AddCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eImprovement = eImprovement;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

// Linux XP2 RVA 0x2a78980
void Culture::RemoveCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eImprovement == eImprovement && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a78b50
bool Culture::IsCultureBombTrigger(ImprovementTypes eImprovement, bool * bCapturesOwnedTiles) const {
    bool found = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eImprovement != eImprovement) continue;
        if (!bCapturesOwnedTiles) return true;
        if (row.m_bCapturesOwnedTerritory) {
            *bCapturesOwnedTiles = true;
            return true;
        }
        found = true;
    }
    if (found) *bCapturesOwnedTiles = false;
    return found;
}

// Linux XP2 RVA 0x2a7ca10
void Culture::SetFavorPerTurnFromBuilding(BuildingTypes eBuilding, int iFavor) {
    if (eBuilding == BuildingTypes(-1)) return;
    for (auto& row : m_aBuildingFavorList.edit()) {
        if (row.m_eBuilding == eBuilding) {
            row.m_iFavorPerTurn = iFavor;
            return;
        }
    }
    BuildingFavor row;
    row.m_eBuilding = eBuilding;
    row.m_iFavorPerTurn = iFavor;
    m_aBuildingFavorList.edit().push_back(row);
}

// Linux XP2 RVA 0x2a7cab0
int Culture::GetFavorPerTurnFromBuilding(BuildingTypes eBuilding) const {
    if (eBuilding == BuildingTypes(-1)) return 0;
    for (const auto& row : m_aBuildingFavorList.get()) {
        if (row.m_eBuilding == eBuilding) return row.m_iFavorPerTurn;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7c890
void Culture::SetFavorPerTurnFromPolicy(PolicyTypes ePolicy, int iFavor) {
    if (ePolicy == PolicyTypes(-1)) return;
    for (auto& row : m_aPolicyFavorList.edit()) {
        if (row.m_ePolicy == ePolicy) {
            row.m_iFavorPerTurn = iFavor;
            return;
        }
    }
    PolicyFavor row;
    row.m_ePolicy = ePolicy;
    row.m_iFavorPerTurn = iFavor;
    m_aPolicyFavorList.edit().push_back(row);
}

// Linux XP2 RVA 0x2a7c930
int Culture::GetFavorPerTurnFromPolicy(PolicyTypes ePolicy) const {
    if (ePolicy == PolicyTypes(-1)) return 0;
    for (const auto& row : m_aPolicyFavorList.get()) {
        if (row.m_ePolicy == ePolicy) return row.m_iFavorPerTurn;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cc60
void Culture::SetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iMod) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = iMod;
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7ccc0
void Culture::ChangeGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iModDelta) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = static_cast<int>(static_cast<uint>(row.m_iTourismMod) + iModDelta);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7cd90
void Culture::SetGreatWorkObjectNoTourism(GreatWorkObjectTypes eGreatWorkObjectType, bool bNoTourism) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_bNoTourism = bNoTourism;
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7cd20
int Culture::GetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType) const {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return 0;
    for (const auto& row : m_aGreatWorkObjectTourismModifiers.get()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) return row.m_iTourismMod;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cdf0
bool Culture::GetGreatWorkObjectNoTourism(GreatWorkObjectTypes eGreatWorkObjectType) const {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return false;
    for (const auto& row : m_aGreatWorkObjectTourismModifiers.get()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) return row.m_bNoTourism;
    }
    return false;
}

namespace Detail {

int TouristsAt(const eastl::vector<TourismLocation>& locations, int iPlotIndex) {
    for (const auto& location : locations) {
        if (location.m_iPlotIndex == iPlotIndex)
            return location.m_aTouristCounts.size() ? location.m_aTouristCounts[0].m_iTouristCount : 0;
    }
    return 0;
}

} // namespace Detail

// Linux XP2 RVA 0x2a79df0
int Culture::GetTouristsAt(int iPlotIndex) const {
    const auto& locations = m_aTourismLocations.get();
    const auto found = eastl::find_if(locations.begin(), locations.end(), [&iPlotIndex](TourismLocation entry) {
        return entry.m_iPlotIndex == iPlotIndex;
    });
    return found != locations.end() && found->m_aTouristCounts.size()
        ? found->m_aTouristCounts[0].m_iTouristCount : 0;
}

// Linux XP2 RVA 0x2a79c70
void Culture::AddTourismAtPlot(int plot, int tourism) {
    const unsigned percent = 100u + GetPlayer().GetCulture().GetTourismModifier();
    const int amount = static_cast<int>(percent * tourism) / 100;
    auto first = m_aTourismLocations.edit().begin();
    auto last = m_aTourismLocations.edit().end();
    auto found = eastl::find_if(first, last, [&plot](TourismLocation entry) {
        return entry.m_iPlotIndex == plot;
    });
    if (found == m_aTourismLocations.edit().end()) {
        TourismLocation entry;
        entry.m_iPlotIndex = plot;
        entry.m_iLifetimeTourism = amount;
        entry.m_aTouristCounts.clear();
        m_aTourismLocations.edit().push_back(entry);
    } else {
        found->m_iLifetimeTourism = static_cast<int>(static_cast<unsigned>(found->m_iLifetimeTourism) + amount);
    }
}

// Linux XP2 RVA 0x2a78050
bool Culture::HasCivicsFor(BuildingTypes type) const {
    const auto& civics = Definitions::GetCivicDefinitions();
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(type));
    bool allowed = row != nullptr;
    if (allowed && row->GetPrereqCivic()) {
        const auto hash = Utilities::MakeHash(row->GetPrereqCivic());
        auto found = std::find_if(civics.begin(), civics.end(), [&hash](const Definition::Civic* const& civic) {
            return civic->GetTypeHash() == hash;
        });
        allowed = found == civics.end() || HasCivic(CivicTypes((*found)->GetCollectionIndex()));
    }
    return allowed;
}

// Linux XP2 RVA 0x2a78250
bool Culture::HasCivicsFor(DistrictTypes type) const {
    const auto& civics = Definitions::GetCivicDefinitions();
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(type));
    bool allowed = row != nullptr;
    if (allowed && row->GetPrereqCivic()) {
        const auto hash = Utilities::MakeHash(row->GetPrereqCivic());
        auto found = std::find_if(civics.begin(), civics.end(), [&hash](const Definition::Civic* const& civic) {
            return civic->GetTypeHash() == hash;
        });
        allowed = found == civics.end() || HasCivic(CivicTypes((*found)->GetCollectionIndex()));
    }
    return allowed;
}

} // namespace GameCore::Player
