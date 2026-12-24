#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205c90
GameCore::Definition::PrevailingWind * PrevailingWindCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241f40
    auto* row = new PrevailingWind();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDirectionType(query->GetText(1));
    row->SetMaximumLatitude(query->GetInt(2));
    row->SetMinimumLatitude(query->GetInt(3));
    row->SetWeight(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x2205d60
const char * PrevailingWindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PrevailingWinds";
}

// Linux XP2 RVA 0x2205d70
const char * PrevailingWindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DirectionType, MaximumLatitude, MinimumLatitude, Weight FROM PrevailingWinds ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
