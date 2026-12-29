#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Policy_GovernmentExclusive_XP2.cpp.h"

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

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22058f0
GameCore::Definition::Policy_GovernmentExclusive_XP2 * Policy_GovernmentExclusive_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241c20
    auto* row = new Policy_GovernmentExclusive_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentType(nullptr);
    } else {
        row->SetGovernmentType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPolicyType(nullptr);
    } else {
        row->SetPolicyType(query->GetText(2));
    }
    return row;
}

} // namespace GameCore::Definition
