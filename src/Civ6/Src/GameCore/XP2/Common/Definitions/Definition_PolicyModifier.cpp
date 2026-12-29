#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205770
GameCore::Definition::PolicyModifier * PolicyModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241bb0
    auto* row = new PolicyModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetPolicyType(query->GetText(2));
    return row;
}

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

// Linux XP2 RVA 0x2205810
const char * PolicyModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PolicyModifiers";
}

// Linux XP2 RVA 0x2205820
const char * PolicyModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, PolicyType FROM PolicyModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
