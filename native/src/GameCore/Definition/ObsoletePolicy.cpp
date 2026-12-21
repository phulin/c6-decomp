#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Policy.hpp"

// Linux XP2 RVA 0x2241290
void GameCore::Definition::ObsoletePolicy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a690
int32 GameCore::Definition::ObsoletePolicy::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22eece0
void GameCore::Definition::ObsoletePolicy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char * obsoletePolicy) {
    if (obsoletePolicy) m_ObsoletePolicy = obsoletePolicy;
    else m_ObsoletePolicy.Clear();
}

// Linux XP2 RVA 0x2204ee0
void ObsoletePolicy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
    } else {
        m_PolicyType.Empty();
    }
}

// Linux XP2 RVA 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass) {
    if (requiresAvailableGreatPersonClass) m_RequiresAvailableGreatPersonClass = requiresAvailableGreatPersonClass;
    else m_RequiresAvailableGreatPersonClass.Clear();
}

// Linux XP2 RVA 0x229a6b0
void ObsoletePolicy::SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference) { m_ObsoletePolicyReference = obsoletePolicyReference; }

// Linux XP2 RVA 0x229a6e0
void ObsoletePolicy::SetPolicyReference(const GameCore::Definition::Policy * policyReference) { m_PolicyReference = policyReference; }

// Linux XP2 RVA 0x229a710
void ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference) { m_RequiresAvailableGreatPersonClassReference = requiresAvailableGreatPersonClassReference; }

// Linux XP2 RVA 0x231d3e0
void ObsoletePolicy::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a80fc0
const GameCore::Definition::Policy * ObsoletePolicy::GetPolicyReference() const { return m_PolicyReference; }

// Linux XP2 RVA 0x2a80fd0
const char * ObsoletePolicy::GetObsoletePolicy() const { return m_ObsoletePolicy.IsValid() ? m_ObsoletePolicy.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2a81000
const GameCore::Definition::Policy * ObsoletePolicy::GetObsoletePolicyReference() const { return m_ObsoletePolicyReference; }

// Linux XP2 RVA 0x2a81010
const char * ObsoletePolicy::GetRequiresAvailableGreatPersonClass() const { return m_RequiresAvailableGreatPersonClass.IsValid() ? m_RequiresAvailableGreatPersonClass.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2a81040
const GameCore::Definition::GreatPersonClass * ObsoletePolicy::GetRequiresAvailableGreatPersonClassReference() const { return m_RequiresAvailableGreatPersonClassReference; }

// Linux XP2 RVA 0x2241210
ObsoletePolicy::ObsoletePolicy() = default;

// Linux XP2 RVA 0x227e7c0
// Linux XP2 RVA 0x227e800
ObsoletePolicy::~ObsoletePolicy() = default;

} // namespace GameCore::Definition
