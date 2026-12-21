#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_MODE.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206ca0
GameCore::Definition::Project_MODE * Project_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243500
    auto* row = new Project_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqImprovement(nullptr);
    } else {
        row->SetPrereqImprovement(query->GetText(1));
    }
    row->SetProjectType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(3));
    }
    return row;
}

// Linux XP2 RVA 0x2206da0
const char * Project_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_MODE";
}

// Linux XP2 RVA 0x2206db0
const char * Project_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqImprovement, ProjectType, ResourceType FROM Projects_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
