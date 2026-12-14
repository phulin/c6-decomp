#include "GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/unit_rebellion_tag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e610
Unit_RebellionTag* Unit_RebellionTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Unit_RebellionTag>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetForbiddenTag(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetNumCreated(query->GetInt(2));
    row->SetRebellionLevel(query->GetInt(3));
    row->SetTag(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x221e710
const char* Unit_RebellionTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_RebellionTags";
}

// Linux XP2 RVA 0x221e720
const char* Unit_RebellionTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ForbiddenTag, NumCreated, RebellionLevel, Tag FROM Unit_RebellionTags ORDER BY rowid";
}

} // namespace GameCore::Definition
