#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203d60
GameCore::Definition::NamedMountainCivilization * NamedMountainCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<NamedMountainCivilization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2203e00
const char * NamedMountainCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountainCivilizations";
}

// Linux XP2 RVA 0x2203e10
const char * NamedMountainCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedMountainType FROM NamedMountainCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
