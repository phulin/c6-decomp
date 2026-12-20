#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204450
GameCore::Definition::NamedSeaCivilization * NamedSeaCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<NamedSeaCivilization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedSeaType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x22044f0
const char * NamedSeaCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedSeaCivilizations";
}

// Linux XP2 RVA 0x2204500
const char * NamedSeaCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedSeaType FROM NamedSeaCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
