#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205830
void Policy_GovernmentExclusive_XP2::SetGovernmentType(const char* governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.reset();
}

// Linux XP2 RVA 0x2205890
void Policy_GovernmentExclusive_XP2::SetPolicyType(const char* policyType) {
    if (policyType) m_PolicyType = policyType;
    else m_PolicyType.reset();
}

// Linux XP2 RVA 0x2241c20
Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2() = default;

// Linux XP2 RVA 0x227e990
// Linux XP2 RVA 0x227e9c0
Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2() = default;

// Linux XP2 RVA 0x231d4b0
void Policy_GovernmentExclusive_XP2::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2241c80
    void Policy_GovernmentExclusive_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f0010
    void Policy_GovernmentExclusive_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2a80f40
    [[nodiscard]] const char* Policy_GovernmentExclusive_XP2::GetGovernmentType() const { return m_GovernmentType ? m_GovernmentType->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a80f10
    [[nodiscard]] const char* Policy_GovernmentExclusive_XP2::GetPolicyType() const { return m_PolicyType ? m_PolicyType->c_str() : nullptr; }

}
