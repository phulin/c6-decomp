#include "String/BasicT.inl"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2241c10
void GameCore::Definition::PolicyModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a7e0
int32 GameCore::Definition::PolicyModifier::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f0b30
void GameCore::Definition::PolicyModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205730
void PolicyModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x2205750
void PolicyModifier::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
    } else {
        m_PolicyType.Empty();
    }
}

// Linux XP2 RVA 0x231d520
void PolicyModifier::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2241bb0
PolicyModifier::PolicyModifier() = default;

// Linux XP2 RVA 0x227e940
// Linux XP2 RVA 0x227e970
PolicyModifier::~PolicyModifier() = default;

} // namespace GameCore::Definition
