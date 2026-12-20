#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206f40
GameCore::Definition::Project_XP1 * Project_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Project_XP1>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIdentityPerCitizenChange(query->GetFloat(1));
    row->SetProjectType(query->GetText(2));
    row->SetIsUnlocksFromEffect(query->GetBool(3));
    return row.release();
}

// Linux XP2 RVA 0x2207000
const char * Project_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_XP1";
}

// Linux XP2 RVA 0x2207010
const char * Project_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, IdentityPerCitizenChange, ProjectType, UnlocksFromEffect FROM Projects_XP1 ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
