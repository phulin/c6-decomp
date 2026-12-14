#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/named_river_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204200
NamedRiverCivilization* NamedRiverCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<NamedRiverCivilization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x22042a0
const char* NamedRiverCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRiverCivilizations";
}

// Linux XP2 RVA 0x22042b0
const char* NamedRiverCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedRiverType FROM NamedRiverCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
