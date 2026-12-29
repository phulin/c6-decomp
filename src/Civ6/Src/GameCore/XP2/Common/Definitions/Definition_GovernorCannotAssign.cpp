#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "au/GameCore/Definition/GovernorCannotAssignCollectionBuilder.cpp.h"

namespace GameCore::Definition {

GameCore::Definition::GovernorCannotAssign * GovernorCannotAssignCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236c00
    auto* row = new GovernorCannotAssign();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCannotAssign(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
