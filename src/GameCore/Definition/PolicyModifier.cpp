#include "GameCore/Definition/PolicyModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205730
void PolicyModifier::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x2205750
void PolicyModifier::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
}

// Linux XP2 RVA 0x2241bb0
PolicyModifier::PolicyModifier() = default;

// Linux XP2 RVA 0x227e940
// Linux XP2 RVA 0x227e970
PolicyModifier::~PolicyModifier() = default;

// Linux XP2 RVA 0x231d520
void PolicyModifier::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a7e0
    [[nodiscard]] std::int32_t PolicyModifier::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2241c10
    void PolicyModifier::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f0b30
    void PolicyModifier::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
