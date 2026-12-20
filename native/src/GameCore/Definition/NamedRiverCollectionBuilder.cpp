#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedRiver.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22040e0
GameCore::Definition::NamedRiver * NamedRiverCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<NamedRiver>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2204190
const char * NamedRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRivers";
}

// Linux XP2 RVA 0x22041a0
const char * NamedRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedRiverType FROM NamedRivers ORDER BY rowid";
}

} // namespace GameCore::Definition
