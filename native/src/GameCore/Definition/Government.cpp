#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Government.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c300
void Government::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2235cf0
Government::Government() = default;

// Linux XP2 RVA 0x227c4d0
// Linux XP2 RVA 0x227c560
Government::~Government() = default;

// Linux XP2 RVA 0x22884e0
int32 Government::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2235e50
void Government::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2036410
uint32 Government::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22d14d0
void Government::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x203c740
uint32 Government::GetTypeHash() const {
    return m_GovernmentTypeHash;
}

// Linux XP2 RVA 0x231c330
const char * Government::GetTypeName() const {
    return m_GovernmentType.c_str();
}

// Linux XP2 RVA 0x21fa980
void Government::SetAccumulatedBonusDesc(const char * accumulatedBonusDesc) {
    if (accumulatedBonusDesc) m_AccumulatedBonusDesc = accumulatedBonusDesc;
    else m_AccumulatedBonusDesc.Empty();
}

// Linux XP2 RVA 0x21fa9a0
void Government::SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc) {
    if (accumulatedBonusShortDesc) m_AccumulatedBonusShortDesc = accumulatedBonusShortDesc;
    else m_AccumulatedBonusShortDesc.Empty();
}

// Linux XP2 RVA 0x21fa9c0
void Government::SetBonusType(const char * bonusType) {
    if (bonusType) m_BonusType = bonusType;
    else m_BonusType.Empty();
}

// Linux XP2 RVA 0x203afb0
const char * Government::GetGovernmentType() const {
    return m_GovernmentType.c_str();
}

// Linux XP2 RVA 0x2a80f70
uint32 Government::GetGovernmentTypeHash() const {
    return m_GovernmentTypeHash;
}

// Linux XP2 RVA 0x21fa9e0
void Government::SetGovernmentType(const char * governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.Empty();
    m_GovernmentTypeHash = governmentType ? GameCore::Utilities::MakeHash(governmentType) : 0;
}

// Linux XP2 RVA 0x2b25a40
int32 Government::GetInfluencePointsPerTurn() const {
    return m_InfluencePointsPerTurn;
}

// Linux XP2 RVA 0x2235e60
void Government::SetInfluencePointsPerTurn(int32 influencePointsPerTurn) {
    m_InfluencePointsPerTurn = influencePointsPerTurn;
}

// Linux XP2 RVA 0x2b25a50
int32 Government::GetInfluencePointsThreshold() const {
    return m_InfluencePointsThreshold;
}

// Linux XP2 RVA 0x2235e70
void Government::SetInfluencePointsThreshold(int32 influencePointsThreshold) {
    m_InfluencePointsThreshold = influencePointsThreshold;
}

// Linux XP2 RVA 0x2b25ac0
int32 Government::GetInfluenceTokensPerThreshold() const {
    return m_InfluenceTokensPerThreshold;
}

// Linux XP2 RVA 0x2235e80
void Government::SetInfluenceTokensPerThreshold(int32 influenceTokensPerThreshold) {
    m_InfluenceTokensPerThreshold = influenceTokensPerThreshold;
}

// Linux XP2 RVA 0x21faa20
void Government::SetInherentBonusDesc(const char * inherentBonusDesc) {
    if (inherentBonusDesc) m_InherentBonusDesc = inherentBonusDesc;
    else m_InherentBonusDesc.Empty();
}

// Linux XP2 RVA 0x2645860
const char * Government::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x21faa40
void Government::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x24238f0
int32 Government::GetOtherGovernmentIntolerance() const {
    return m_OtherGovernmentIntolerance;
}

// Linux XP2 RVA 0x2235e90
void Government::SetOtherGovernmentIntolerance(int32 otherGovernmentIntolerance) {
    m_OtherGovernmentIntolerance = otherGovernmentIntolerance;
}

// Linux XP2 RVA 0x21faa60
void Government::SetPolicyToUnlock(const char * policyToUnlock) {
    if (policyToUnlock) m_PolicyToUnlock = ::String::Basic(policyToUnlock);
    else m_PolicyToUnlock.Clear();
}

// Linux XP2 RVA 0x21faac0
void Government::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2849cb0
const char * Government::GetTier() const {
    return m_Tier.IsValid() ? m_Tier.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21fab20
void Government::SetTier(const char * tier) {
    if (tier) m_Tier = ::String::Basic(tier);
    else m_Tier.Clear();
}

// Linux XP2 RVA 0x21d5b70
const Government_SlotCountReferenceCollection & Government::GetGovernmentSlotsReference() const {
    return m_GovernmentSlotsReference;
}

// Linux XP2 RVA 0x2294ca0
void Government::SetGovernmentSlotsReference(Government_SlotCountReferenceCollection && governmentSlotsReference) {
    m_GovernmentSlotsReference = std::move(governmentSlotsReference);
}

// Linux XP2 RVA 0x2a80ee0
const Policy * Government::GetPolicyToUnlockReference() const {
    return m_PolicyToUnlockReference;
}

// Linux XP2 RVA 0x2294d60
void Government::SetPolicyToUnlockReference(const Policy * policyToUnlockReference) {
    m_PolicyToUnlockReference = policyToUnlockReference;
}

// Linux XP2 RVA 0x2a80f80
const Civic * Government::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}

// Linux XP2 RVA 0x2294d90
void Government::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}

// Linux XP2 RVA 0x2294dc0
void Government::SetStartingGovernmentCollection(StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    m_StartingGovernmentCollection = std::move(startingGovernmentCollection);
}

} // namespace GameCore::Definition
