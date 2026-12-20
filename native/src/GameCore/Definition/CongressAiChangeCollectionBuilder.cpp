#include "GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0d10
GameCore::Definition::CongressAiChange * CongressAiChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<CongressAiChange>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiscussionType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetPseudoYieldType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetResolutionType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetValue(query->GetInt(4));
    row->SetYieldType(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    return row.release();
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
