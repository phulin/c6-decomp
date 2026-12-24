#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb780
GameCore::Definition::GovernorCannotAssign * GovernorCannotAssignCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236c00
    auto* row = new GovernorCannotAssign();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCannotAssign(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fb820
const char * GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorsCannotAssign";
}

// Linux XP2 RVA 0x21fb830
const char * GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CannotAssign, GovernorType FROM GovernorsCannotAssign ORDER BY rowid";
}

} // namespace GameCore::Definition
