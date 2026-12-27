#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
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
