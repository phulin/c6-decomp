#include "Database/Interfaces.hpp"
#include "GameCore/Player/Governors.hpp"
#include <memory>
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb780
GovernorCannotAssign* GovernorCannotAssignCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<GovernorCannotAssign>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCannotAssign(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21fb820
const char* GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorsCannotAssign";
}

// Linux XP2 RVA 0x21fb830
const char* GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CannotAssign, GovernorType FROM GovernorsCannotAssign ORDER BY rowid";
}

} // namespace GameCore::Definition
