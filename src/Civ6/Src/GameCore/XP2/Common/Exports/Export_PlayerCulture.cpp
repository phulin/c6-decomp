#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetPolicyDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulture.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e200
PlayerCulture::PlayerCulture(GameCore::Player::Culture * pkCulture)
    : m_pkPlayerCulture(pkCulture), m_pkCachePlayerCulture(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8e240
PlayerCulture::PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture)
    : m_pkPlayerCulture(nullptr), m_pkCachePlayerCulture(pkCulture), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8e2f0
void PlayerCulture::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e1e0
void PlayerCulture::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8e1f0
void * PlayerCulture::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8e290
void * PlayerCulture::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerCulture1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerCulture1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8eb40
bool PlayerCulture::CanProgress(GameCore::CivicTypes eCivic) const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->CanProgress(eCivic);
    return m_pkPlayerCulture->CanProgress(eCivic);
}

// Linux XP2 RVA 0x2c8eb90
bool PlayerCulture::CivicCompletedThisTurn() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->CivicCompletedThisTurn();
    return m_pkPlayerCulture->CivicCompletedThisTurn();
}

// Linux XP2 RVA 0x2c8eb80
void PlayerCulture::FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const {
    if (m_pkPlayerCulture) {
        GameCore::Cache::Player::Culture::Fill(m_pkPlayerCulture, pkBuffer);
        return;
    }
}

// Linux XP2 RVA 0x2c8e490
int PlayerCulture::GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetAnarchyTurns(eGovernment);
    return m_pkPlayerCulture->GetAnarchyTurns(eGovernment);
}

// Linux XP2 RVA 0x2c8ebf0
int PlayerCulture::GetCostToUnlockPolicies() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetCostToUnlockPolicies();
    return m_pkPlayerCulture->GetCostToUnlockPolicies();
}

// Linux XP2 RVA 0x2c8e5c0
int PlayerCulture::GetNumPoliciesUnlocked() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetNumPoliciesUnlocked();
    return m_pkPlayerCulture->GetNumPoliciesUnlocked();
}

// Linux XP2 RVA 0x2c8e5a0
int PlayerCulture::GetNumPolicySlots() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetNumPolicySlots();
    return m_pkPlayerCulture->GetNumPolicySlots();
}

// Linux XP2 RVA 0x2c8e360
int PlayerCulture::GetStaycationers() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetStaycationers();
    return m_pkPlayerCulture->GetStaycationers();
}

// Linux XP2 RVA 0x2c8e380
int PlayerCulture::GetTouristsTo() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetTouristsTo();
    return m_pkPlayerCulture->GetTouristsTo();
}

// Linux XP2 RVA 0x2c8e8b0
int PlayerCulture::GetTurnsLeft(GameCore::CivicTypes eCivic) const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetTurnsLeft(eCivic);
    return m_pkPlayerCulture->GetTurnsLeft(eCivic);
}

// Linux XP2 RVA 0x2c8ebd0
bool PlayerCulture::GovernmentChangeMade() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GovernmentChangeMade();
    return m_pkPlayerCulture->GovernmentChangeMade();
}

// Linux XP2 RVA 0x2c8eb60
bool PlayerCulture::HasCivic(GameCore::CivicTypes eCivic) const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->HasCivic(eCivic);
    return m_pkPlayerCulture->HasCivic(eCivic);
}

// Linux XP2 RVA 0x2c8e3c0
bool PlayerCulture::IsInAnarchy() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->IsInAnarchy();
    return m_pkPlayerCulture->IsInAnarchy();
}

// Linux XP2 RVA 0x2c8ebb0
bool PlayerCulture::PolicyChangeMade() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->PolicyChangeMade();
    return m_pkPlayerCulture->PolicyChangeMade();
}

// Linux XP2 RVA 0x2c8e7f0
bool PlayerCulture::RequestClearSlot(int iSlotIndex) {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->RequestClearSlot(iSlotIndex);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ead0
int PlayerCulture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    auto* at = GameCore::Definitions::GetCivicDefinitions().At(static_cast<unsigned int>(eCivic));
    if (at) {
        if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetCultureCost(static_cast<GameCore::CivicTypes>(at->GetCollectionIndex()));
        return m_pkPlayerCulture->GetCultureCost(static_cast<GameCore::CivicTypes>(at->GetCollectionIndex()));
    }
    return -1;
}

// Linux XP2 RVA 0x2c8e3a0
int PlayerCulture::GetCurrentGovernment() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetCurrentGovernment();
    return static_cast<int>(m_pkPlayerCulture->GetCurrentGovernment());
}

// Linux XP2 RVA 0x2c8e890
int PlayerCulture::GetProgressingCivic() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetProgressingCivic();
    return static_cast<int>(m_pkPlayerCulture->GetProgressingCivic());
}

// Linux XP2 RVA 0x2c8e600
int PlayerCulture::GetSlotPolicy(int iSlotIndex) const {
    if (m_pkCachePlayerCulture) return static_cast<int>(m_pkCachePlayerCulture->GetSlotPolicy(iSlotIndex));
    return static_cast<int>(m_pkPlayerCulture->GetSlotPolicy(iSlotIndex));
}

// Linux XP2 RVA 0x2c8e5e0
int PlayerCulture::GetSlotType(int iSlotIndex) const {
    if (m_pkCachePlayerCulture) return static_cast<int>(m_pkCachePlayerCulture->GetSlotType(iSlotIndex));
    return static_cast<int>(m_pkPlayerCulture->GetSlotType(iSlotIndex));
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e4b0
bool PlayerCulture::CanChangeGovernment(GameCore::HashID governmentHash) const {
    auto& governmentDefinitions = GameCore::Definitions::GetGovernmentDefinitions();
    auto* value = governmentDefinitions.Find(static_cast<unsigned int>(governmentHash));
    if (value) {
        const auto collectionIndex = value->GetCollectionIndex();
        if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->CanChangeGovernment(GameCore::HashID(collectionIndex));
        return m_pkPlayerCulture->CanChangeGovernment(static_cast<GameCore::GovernmentTypes>(collectionIndex));
    }
    return false;
}

// Linux XP2 RVA 0x2c8e720
bool PlayerCulture::CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const {
    auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    auto* value = policyDefinitions.Find(static_cast<unsigned int>(ePolicyHash));
    if (value) return m_pkPlayerCulture->CanSlotPolicy(static_cast<GameCore::PolicyTypes>(value->GetCollectionIndex()), iSlotIndex);
    return false;
}

// Linux XP2 RVA 0x2c8e300
GameCore::FixedPoint PlayerCulture::GetCultureYield() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetCultureYield();
    return m_pkPlayerCulture->GetCultureYield();
}

// Linux XP2 RVA 0x2c8e810
int PlayerCulture::GetEnactPolicyCost(GameCore::HashID ePolicyHash) const {
    auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    auto* value = policyDefinitions.Find(static_cast<unsigned int>(ePolicyHash));
    if (value) {
        if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetEnactPolicyCost(GameCore::HashID(value->GetCollectionIndex()));
        return m_pkPlayerCulture->GetEnactPolicyCost(static_cast<GameCore::PolicyTypes>(value->GetCollectionIndex()));
    }
    return -1;
}

// Linux XP2 RVA 0x2c8e330
GameCore::FixedPoint PlayerCulture::GetLifetimeCulture() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->GetLifetimeCulture();
    return m_pkPlayerCulture->GetLifetimeCulture();
}

// Linux XP2 RVA 0x2c8e3e0
bool PlayerCulture::IsGovernmentUnlocked(GameCore::HashID governmentHash) const {
    auto& governmentDefinitions = GameCore::Definitions::GetGovernmentDefinitions();
    auto* value = governmentDefinitions.Find(static_cast<unsigned int>(governmentHash));
    if (value) {
        const auto collectionIndex = value->GetCollectionIndex();
        if (m_pkCachePlayerCulture) {
            if (m_pkCachePlayerCulture->DoesLockExist(static_cast<GameCore::GovernmentTypes>(collectionIndex))) {
                if (m_pkCachePlayerCulture->IsGovernmentUnlocked(GameCore::HashID(collectionIndex))) return true;
                return false;
            }
            return true;
        }
        if (m_pkPlayerCulture->DoesLockExist(static_cast<GameCore::GovernmentTypes>(collectionIndex)) && !m_pkPlayerCulture->IsGovernmentUnlocked(static_cast<GameCore::GovernmentTypes>(collectionIndex))) return false;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c8e6d0
bool PlayerCulture::IsPolicyObsolete(GameCore::HashID ePolicyHash) const {
    auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    auto* value = policyDefinitions.Find(static_cast<unsigned int>(ePolicyHash));
    if (value) return m_pkPlayerCulture->IsPolicyObsolete(static_cast<GameCore::PolicyTypes>(value->GetCollectionIndex()));
    return false;
}

// Linux XP2 RVA 0x2c8e620
bool PlayerCulture::IsPolicyUnlocked(GameCore::HashID ePolicyHash) const {
    auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    auto* value = policyDefinitions.Find(static_cast<unsigned int>(ePolicyHash));
    if (value) {
        const auto collectionIndex = value->GetCollectionIndex();
        if (m_pkCachePlayerCulture) {
            if (m_pkCachePlayerCulture->DoesLockExist(static_cast<GameCore::PolicyTypes>(collectionIndex))) {
                if (m_pkCachePlayerCulture->IsPolicyUnlocked(GameCore::HashID(collectionIndex))) return true;
                return false;
            }
            return true;
        }
        if (m_pkPlayerCulture->DoesLockExist(static_cast<GameCore::PolicyTypes>(collectionIndex)) && !m_pkPlayerCulture->IsPolicyUnlocked(static_cast<GameCore::PolicyTypes>(collectionIndex))) return false;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c8e530
bool PlayerCulture::RequestChangeGovernment(GameCore::HashID governmentHash) {
    auto& governmentDefinitions = GameCore::Definitions::GetGovernmentDefinitions();
    auto* value = governmentDefinitions.Find(static_cast<unsigned int>(governmentHash));
    if (value) {
        const auto collectionIndex = value->GetCollectionIndex();
        if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->RequestChangeGovernment(GameCore::HashID(collectionIndex));
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2c8e780
bool PlayerCulture::RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) {
    auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    auto* value = policyDefinitions.Find(static_cast<unsigned int>(ePolicyHash));
    if (value && m_pkCachePlayerCulture) return m_pkCachePlayerCulture->RequestEnactPolicy(GameCore::HashID(value->GetCollectionIndex()), iSlotIndex);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e9f0
void PlayerCulture::GetBoostList(bool * pkBuffer, uint uiBufferSize) const {
    const auto boostListSize = GetBoostListSize();
    if ((boostListSize <= uiBufferSize ? GetBoostListSize() : uiBufferSize) != 0) memcpy(pkBuffer, &(m_pkCachePlayerCulture ? &m_pkCachePlayerCulture->m_kValues.m_abBoostTriggered : &m_pkPlayerCulture->m_abBoostTriggered.get())->front(), (boostListSize <= uiBufferSize ? GetBoostListSize() : uiBufferSize));
}

// Linux XP2 RVA 0x2c8e9d0
uint PlayerCulture::GetBoostListSize() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->m_kValues.m_abBoostTriggered.size();
    return m_pkPlayerCulture->m_uiCivicArraySize.get();
}

// Linux XP2 RVA 0x2c8e8f0
void PlayerCulture::GetCivicList(bool * pkBuffer, uint uiBufferSize) const {
    const auto civicListSize = GetCivicListSize();
    if ((civicListSize <= uiBufferSize ? GetCivicListSize() : uiBufferSize) != 0) memcpy(pkBuffer, &(m_pkCachePlayerCulture ? &m_pkCachePlayerCulture->m_kValues.m_abHasCivic : &m_pkPlayerCulture->m_abHasCivic.get())->front(), (civicListSize <= uiBufferSize ? GetCivicListSize() : uiBufferSize));
}

// Linux XP2 RVA 0x2c8e8d0
uint PlayerCulture::GetCivicListSize() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->m_kValues.m_abHasCivic.size();
    return m_pkPlayerCulture->m_uiCivicArraySize.get();
}

// Linux XP2 RVA 0x2c8e970
void PlayerCulture::GetCivicProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const {
    const auto civicProgressListSize = GetCivicProgressListSize();
    if ((civicProgressListSize <= uiBufferSize ? GetCivicProgressListSize() : uiBufferSize) != 0) memcpy(pkBuffer, &(m_pkCachePlayerCulture ? &m_pkCachePlayerCulture->m_kValues.m_axCulturalProgress : &m_pkPlayerCulture->m_axCulturalProgress.get())->front(), (civicProgressListSize <= uiBufferSize ? GetCivicProgressListSize() : uiBufferSize) << 2);
}

// Linux XP2 RVA 0x2c8e950
uint PlayerCulture::GetCivicProgressListSize() const {
    if (m_pkCachePlayerCulture) return m_pkCachePlayerCulture->m_kValues.m_axCulturalProgress.size();
    return m_pkPlayerCulture->m_uiCivicArraySize.get();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

void PlayerCulture::GetCanTriggerBoostList(bool * pbList, uint uiListSize) const {
    const uint size = uiListSize < PlayerCulture::GetBoostListSize() ? uiListSize : PlayerCulture::GetBoostListSize();
    if (size != 0) {
        for (uint i = 0; i < size; ++i) {
            if (m_pkCachePlayerCulture) pbList[i] = m_pkCachePlayerCulture->CanTriggerBoost(static_cast<GameCore::CivicTypes>(i));
            else pbList[i] = m_pkPlayerCulture->CanTriggerBoost(static_cast<GameCore::CivicTypes>(i));
        }
    }
}

} // namespace GameCore::Exports
