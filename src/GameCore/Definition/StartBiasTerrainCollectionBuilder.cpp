#include "GameCore/Definition/StartBiasTerrainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217fe0
GameCore::Definition::StartBiasTerrain * StartBiasTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226eb70
    auto* row = new StartBiasTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    row->SetTier(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x22180a0
const char * StartBiasTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasTerrains";
}

// Linux XP2 RVA 0x22180b0
const char * StartBiasTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TerrainType, Tier FROM StartBiasTerrains ORDER BY rowid";
}

} // namespace GameCore::Definition
