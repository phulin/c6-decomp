#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.parts/AllowedMove.auto.inl"

// Linux XP2 RVA 0x2113cf0
int32 GameCore::Definition::AllowedMove::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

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

// Linux XP2 RVA 0x21e9190
void AllowedMove::SetAllowedMoveType(const char * allowedMoveType) {
    if (allowedMoveType) {
        m_AllowedMoveType = allowedMoveType;
        m_AllowedMoveTypeHash = GameCore::Utilities::MakeHash(allowedMoveType);
    } else {
        m_AllowedMoveType.Empty();
        m_AllowedMoveTypeHash = 0;
    }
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
