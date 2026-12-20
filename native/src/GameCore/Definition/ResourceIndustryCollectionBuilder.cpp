#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215860
GameCore::Definition::ResourceIndustry * ResourceIndustryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<ResourceIndustry>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceEffect(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetResourceEffectTExt(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetResourceType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x2215960
const char * ResourceIndustryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResourceIndustries";
}

// Linux XP2 RVA 0x2215970
const char * ResourceIndustryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceEffect, ResourceEffectTExt, ResourceType FROM ResourceIndustries ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
