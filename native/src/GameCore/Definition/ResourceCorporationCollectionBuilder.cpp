#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215640
GameCore::Definition::ResourceCorporation * ResourceCorporationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<ResourceCorporation>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceEffect(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetResourceEffectTExt(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetResourceType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x2215740
const char * ResourceCorporationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResourceCorporations";
}

// Linux XP2 RVA 0x2215750
const char * ResourceCorporationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceEffect, ResourceEffectTExt, ResourceType FROM ResourceCorporations ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
