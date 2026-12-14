#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/target_type.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219420
TargetType* TargetTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<TargetType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTargetType(query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x22194a0
const char* TargetTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TargetTypes";
}

// Linux XP2 RVA 0x22194b0
const char* TargetTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TargetType FROM TargetTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
