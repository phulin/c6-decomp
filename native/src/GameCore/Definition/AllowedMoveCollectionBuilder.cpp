#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AllowedMove.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e91d0
GameCore::Definition::AllowedMove * AllowedMoveCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221ab0
    auto* row = new AllowedMove();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAllowedMoveType(query->GetText(1));
    row->SetIsIsHomeland(query->GetBool(2));
    row->SetIsIsTactical(query->GetBool(3));
    row->SetValue(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21e92b0
const char * AllowedMoveCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AllowedMoves";
}

// Linux XP2 RVA 0x21e92c0
const char * AllowedMoveCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowedMoveType, IsHomeland, IsTactical, Value FROM AllowedMoves ORDER BY rowid";
}

} // namespace GameCore::Definition
