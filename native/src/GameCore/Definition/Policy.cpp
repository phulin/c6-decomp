#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Policy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20364d0
uint32 GameCore::Definition::Policy::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2036890
uint32 GameCore::Definition::Policy::GetTypeHash() const {
    return m_PolicyTypeHash;
}

// Linux XP2 RVA 0x210c7d0
int32 GameCore::Definition::Policy::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21d5fb0
uint32 GameCore::Definition::Policy::GetPolicyTypeHash() const {
    return m_PolicyTypeHash;
}

// Linux XP2 RVA 0x2241750
void GameCore::Definition::Policy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2241760
void GameCore::Definition::Policy::SetIsExplicitUnlock(bool explicitUnlock) {
    this->m_ExplicitUnlock = explicitUnlock;
}

// Linux XP2 RVA 0x22ef820
void GameCore::Definition::Policy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a80e50
bool GameCore::Definition::Policy::IsExplicitUnlock() const {
    return m_ExplicitUnlock;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2036800
const GameCore::Definition::GovernmentSlot * Policy::GetSlotReference() const { return m_SlotReference; }

// Linux XP2 RVA 0x20368f0
const GameCore::Definition::Civic * Policy::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x203b140
const char * Policy::GetPolicyType() const { return m_PolicyType.c_str(); }

// Linux XP2 RVA 0x2205320
void Policy::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2205380
void Policy::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) m_GovernmentSlotType = governmentSlotType;
    else m_GovernmentSlotType.Empty();
}

// Linux XP2 RVA 0x22053a0
void Policy::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x22053c0
void Policy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2205400
void Policy::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2205460
void Policy::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x229aae0
void Policy::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x229ab10
void Policy::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x229ab40
void Policy::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) { m_SlotReference = slotReference; }

// Linux XP2 RVA 0x231d450
void Policy::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d480
const char * Policy::GetTypeName() const { return m_PolicyType.c_str(); }

// Linux XP2 RVA 0x26ae220
const GameCore::Definition::Technology * Policy::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2849c90
const char * Policy::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.c_str();
}

// Linux XP2 RVA 0x295ba60
const char * Policy::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2241660
Policy::Policy() = default;

// Linux XP2 RVA 0x227e890
// Linux XP2 RVA 0x227e8f0
Policy::~Policy() = default;

// Linux XP2 RVA 0x2a80e60
GameCore::Optional<bool> Policy::IsRequiresGovernmentUnlock() const {
    return m_RequiresGovernmentUnlock;
}

// Linux XP2 RVA 0x2241770
void Policy::SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock) {
    m_RequiresGovernmentUnlock = requiresGovernmentUnlock;
}

// Linux XP2 RVA 0x229aa20
void Policy::SetPolicyModifiers(PolicyModifierReferenceCollection && policyModifiers) {
    m_PolicyModifiers = std::move(policyModifiers);
}

} // namespace GameCore::Definition
