#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216760
GameCore::Definition::Resource_YieldChange * Resource_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cf90
    auto* row = new Resource_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2216820
const char * Resource_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_YieldChanges";
}

// Linux XP2 RVA 0x2216830
const char * Resource_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
