#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22038c0
GameCore::Definition::NamedDesertCivilization * NamedDesertCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fb80
    auto* row = new NamedDesertCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203960
const char * NamedDesertCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDesertCivilizations";
}

// Linux XP2 RVA 0x2203970
const char * NamedDesertCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedDesertType FROM NamedDesertCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
