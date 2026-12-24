#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TargetType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219420
GameCore::Definition::TargetType * TargetTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270970
    auto* row = new TargetType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTargetType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x22194a0
const char * TargetTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TargetTypes";
}

// Linux XP2 RVA 0x22194b0
const char * TargetTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TargetType FROM TargetTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
