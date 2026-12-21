#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2241c80
void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f0010
void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205830
void Policy_GovernmentExclusive_XP2::SetGovernmentType(const char * governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.Clear();
}

// Linux XP2 RVA 0x2205890
void Policy_GovernmentExclusive_XP2::SetPolicyType(const char * policyType) {
    if (policyType) m_PolicyType = policyType;
    else m_PolicyType.Clear();
}

// Linux XP2 RVA 0x231d4b0
void Policy_GovernmentExclusive_XP2::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a80f10
const char * Policy_GovernmentExclusive_XP2::GetPolicyType() const { return m_PolicyType.IsValid() ? m_PolicyType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2a80f40
const char * Policy_GovernmentExclusive_XP2::GetGovernmentType() const { return m_GovernmentType.IsValid() ? m_GovernmentType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2241c20
Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2() = default;

// Linux XP2 RVA 0x227e990
// Linux XP2 RVA 0x227e9c0
Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2() = default;

} // namespace GameCore::Definition
