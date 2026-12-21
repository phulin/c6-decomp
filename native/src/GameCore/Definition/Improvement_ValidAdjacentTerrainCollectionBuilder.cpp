#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22006a0
GameCore::Definition::Improvement_ValidAdjacentTerrain * Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c6e0
    auto* row = new Improvement_ValidAdjacentTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2200740
const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentTerrains";
}

// Linux XP2 RVA 0x2200750
const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, TerrainType FROM Improvement_ValidAdjacentTerrains ORDER BY rowid";
}

} // namespace GameCore::Definition
