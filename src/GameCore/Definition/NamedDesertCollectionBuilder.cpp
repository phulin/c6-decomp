#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/named_desert.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22037a0
NamedDesert* NamedDesertCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<NamedDesert>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2203850
const char* NamedDesertCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDeserts";
}

// Linux XP2 RVA 0x2203860
const char* NamedDesertCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedDesertType FROM NamedDeserts ORDER BY rowid";
}

} // namespace GameCore::Definition
