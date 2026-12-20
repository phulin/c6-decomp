#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204580
GameCore::Definition::NamedVolcano * NamedVolcanoCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<NamedVolcano>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedVolcanoType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2204630
const char * NamedVolcanoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoes";
}

// Linux XP2 RVA 0x2204640
const char * NamedVolcanoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedVolcanoType FROM NamedVolcanoes ORDER BY rowid";
}

} // namespace GameCore::Definition
