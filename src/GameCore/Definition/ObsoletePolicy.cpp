#include "GameCore/Definition/ObsoletePolicy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char* obsoletePolicy) {
    if (obsoletePolicy) m_ObsoletePolicy = obsoletePolicy;
    else m_ObsoletePolicy.reset();
}

// Linux XP2 RVA 0x2204ee0
void ObsoletePolicy::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
}

// Linux XP2 RVA 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char* requiresAvailableGreatPersonClass) {
    if (requiresAvailableGreatPersonClass) m_RequiresAvailableGreatPersonClass = requiresAvailableGreatPersonClass;
    else m_RequiresAvailableGreatPersonClass.reset();
}

// Linux XP2 RVA 0x2241210
ObsoletePolicy::ObsoletePolicy() = default;

// Linux XP2 RVA 0x227e7c0
// Linux XP2 RVA 0x227e800
ObsoletePolicy::~ObsoletePolicy() = default;

// Linux XP2 RVA 0x231d3e0
void ObsoletePolicy::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a690
    [[nodiscard]] std::int32_t ObsoletePolicy::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2241290
    void ObsoletePolicy::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22eece0
    void ObsoletePolicy::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a6b0
    void ObsoletePolicy::SetObsoletePolicyReference(const Policy* obsoletePolicyReference) { m_ObsoletePolicyReference = obsoletePolicyReference; }

    // Linux XP2 RVA 0x229a6e0
    void ObsoletePolicy::SetPolicyReference(const Policy* policyReference) { m_PolicyReference = policyReference; }

    // Linux XP2 RVA 0x229a710
    void ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(const GreatPersonClass* requiresAvailableGreatPersonClassReference) { m_RequiresAvailableGreatPersonClassReference = requiresAvailableGreatPersonClassReference; }

    // Linux XP2 RVA 0x2a80fd0
    [[nodiscard]] const char* ObsoletePolicy::GetObsoletePolicy() const { return m_ObsoletePolicy ? m_ObsoletePolicy->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a81000
    [[nodiscard]] const Policy* ObsoletePolicy::GetObsoletePolicyReference() const { return m_ObsoletePolicyReference; }

    // Linux XP2 RVA 0x2a80fc0
    [[nodiscard]] const Policy* ObsoletePolicy::GetPolicyReference() const { return m_PolicyReference; }

    // Linux XP2 RVA 0x2a81010
    [[nodiscard]] const char* ObsoletePolicy::GetRequiresAvailableGreatPersonClass() const { return m_RequiresAvailableGreatPersonClass ? m_RequiresAvailableGreatPersonClass->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a81040
    [[nodiscard]] const GreatPersonClass* ObsoletePolicy::GetRequiresAvailableGreatPersonClassReference() const { return m_RequiresAvailableGreatPersonClassReference; }

}
