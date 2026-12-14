#include "GameCore/Definition/TerrainClassCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/terrain_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219f10
TerrainClass* TerrainClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<TerrainClass>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetTerrainClassType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2219fc0
const char* TerrainClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TerrainClasses";
}

// Linux XP2 RVA 0x2219fd0
const char* TerrainClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, TerrainClassType FROM TerrainClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
