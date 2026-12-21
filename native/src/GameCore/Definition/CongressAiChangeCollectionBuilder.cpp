#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0d10
GameCore::Definition::CongressAiChange * CongressAiChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222af80
    auto* row = new CongressAiChange();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDiscussionType(nullptr);
    } else {
        row->SetDiscussionType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResolutionType(nullptr);
    } else {
        row->SetResolutionType(query->GetText(3));
    }
    row->SetValue(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetYieldType(nullptr);
    } else {
        row->SetYieldType(query->GetText(5));
    }
    return row;
}

// Linux XP2 RVA 0x21f0e90
const char * CongressAiChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CongressAiChanges";
}

// Linux XP2 RVA 0x21f0ea0
const char * CongressAiChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiscussionType, PseudoYieldType, ResolutionType, Value, YieldType FROM "
           "CongressAiChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
