#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.parts/AllowedMove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.parts/AllowedMoveCollectionBuilder.auto.inl"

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

} // namespace GameCore::Definition
