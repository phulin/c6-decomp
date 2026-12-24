#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203b10
GameCore::Definition::NamedLakeCivilization * NamedLakeCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fea0
    auto* row = new NamedLakeCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedLakeType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203bb0
const char * NamedLakeCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedLakeCivilizations";
}

// Linux XP2 RVA 0x2203bc0
const char * NamedLakeCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedLakeType FROM NamedLakeCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
