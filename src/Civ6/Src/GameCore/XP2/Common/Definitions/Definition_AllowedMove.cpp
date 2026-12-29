#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AllowedMoveCollectionBuilder.cpp.h"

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
