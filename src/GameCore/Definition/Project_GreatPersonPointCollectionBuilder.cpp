#include "GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206a20
GameCore::Definition::Project_GreatPersonPoint * Project_GreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243250
    auto* row = new Project_GreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetPointProgressionModel(query->GetText(2));
    row->SetPointProgressionParam1(query->GetInt(3));
    row->SetPoints(query->GetInt(4));
    row->SetProjectType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x2206b20
const char * Project_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_GreatPersonPoints";
}

// Linux XP2 RVA 0x2206b30
const char * Project_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, PointProgressionModel, PointProgressionParam1, Points, "
           "ProjectType FROM Project_GreatPersonPoints ORDER BY rowid";
}

} // namespace GameCore::Definition
