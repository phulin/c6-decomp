#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22046a0
GameCore::Definition::NamedVolcanoCivilization * NamedVolcanoCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<NamedVolcanoCivilization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedVolcanoType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2204740
const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoCivilizations";
}

// Linux XP2 RVA 0x2204750
const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedVolcanoType FROM NamedVolcanoCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
