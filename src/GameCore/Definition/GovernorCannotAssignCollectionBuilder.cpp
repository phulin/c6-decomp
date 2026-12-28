#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "GameCore/Player/Governors.hpp"
#include "au/GameCore/Definition/GovernorCannotAssignCollectionBuilder.cpp.h"

namespace GameCore::Definition {







} // namespace GameCore::Definition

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
