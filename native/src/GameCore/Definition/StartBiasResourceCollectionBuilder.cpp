#include "GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217da0
GameCore::Definition::StartBiasResource * StartBiasResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e790
    auto* row = new StartBiasResource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    row->SetTier(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x2217e60
const char * StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasResources";
}

// Linux XP2 RVA 0x2217e70
const char * StartBiasResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, ResourceType, Tier FROM StartBiasResources ORDER BY rowid";
}

} // namespace GameCore::Definition
