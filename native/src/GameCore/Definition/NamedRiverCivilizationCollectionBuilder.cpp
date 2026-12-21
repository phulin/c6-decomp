#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204200
GameCore::Definition::NamedRiverCivilization * NamedRiverCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240800
    auto* row = new NamedRiverCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22042a0
const char * NamedRiverCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRiverCivilizations";
}

// Linux XP2 RVA 0x22042b0
const char * NamedRiverCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedRiverType FROM NamedRiverCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
