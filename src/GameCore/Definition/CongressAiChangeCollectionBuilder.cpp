#include "GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0d10
CongressAiChange* CongressAiChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<CongressAiChange>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiscussionType(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetPseudoYieldType(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetResolutionType(query->ColumnType(3) == Database::Null ? nullptr : query->GetText(3));
    row->SetValue(query->GetInt(4));
    row->SetYieldType(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    return row.release();
}

// Linux XP2 RVA 0x21f0e90
const char* CongressAiChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CongressAiChanges";
}

// Linux XP2 RVA 0x21f0ea0
const char* CongressAiChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiscussionType, PseudoYieldType, ResolutionType, Value, YieldType FROM "
           "CongressAiChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
