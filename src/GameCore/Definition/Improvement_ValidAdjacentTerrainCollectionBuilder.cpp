#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22006a0
Improvement_ValidAdjacentTerrain* Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Improvement_ValidAdjacentTerrain>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2200740
const char* Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentTerrains";
}

// Linux XP2 RVA 0x2200750
const char* Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, TerrainType FROM Improvement_ValidAdjacentTerrains ORDER BY rowid";
}

} // namespace GameCore::Definition
