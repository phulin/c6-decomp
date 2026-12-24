#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Resource_HarvestCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215e80
GameCore::Definition::Resource_Harvest * Resource_HarvestCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c960
    auto* row = new Resource_Harvest();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAmount(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(2));
    }
    row->SetResourceType(query->GetText(3));
    row->SetYieldType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x2215f80
const char * Resource_HarvestCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Harvests";
}

// Linux XP2 RVA 0x2215f90
const char * Resource_HarvestCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, PrereqTech, ResourceType, YieldType FROM Resource_Harvests ORDER BY rowid";
}

} // namespace GameCore::Definition
