#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/improvement_valid_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200d80
Improvement_ValidTerrain* Improvement_ValidTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Improvement_ValidTerrain>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetPrereqCivic(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetPrereqTech(query->ColumnType(3) == Database::Null ? nullptr : query->GetText(3));
    row->SetTerrainType(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x2200ea0
const char* Improvement_ValidTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidTerrains";
}

// Linux XP2 RVA 0x2200eb0
const char* Improvement_ValidTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, PrereqCivic, PrereqTech, TerrainType FROM Improvement_ValidTerrains "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
