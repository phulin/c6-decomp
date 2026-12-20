#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_MODE.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206ca0
GameCore::Definition::Project_MODE * Project_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Project_MODE>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqImprovement(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetProjectType(query->GetText(2));
    row->SetResourceType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    return row.release();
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
