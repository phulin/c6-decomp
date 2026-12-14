#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/named_mountain_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203d60
NamedMountainCivilization* NamedMountainCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<NamedMountainCivilization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2203e00
const char* NamedMountainCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountainCivilizations";
}

// Linux XP2 RVA 0x2203e10
const char* NamedMountainCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedMountainType FROM NamedMountainCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
