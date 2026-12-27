#pragma once
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
namespace GameCore::Definition {
inline GameCore::Definition::GovernorCannotAssign * GovernorCannotAssignCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236c00
    auto* row = new GovernorCannotAssign();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCannotAssign(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}
}
namespace GameCore::Definition {
inline const char * GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorsCannotAssign";
}
}
namespace GameCore::Definition {
inline const char * GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CannotAssign, GovernorType FROM GovernorsCannotAssign ORDER BY rowid";
}
}
