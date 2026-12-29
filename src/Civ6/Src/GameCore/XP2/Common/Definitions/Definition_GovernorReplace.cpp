#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GovernorReplaceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc020
GameCore::Definition::GovernorReplace * GovernorReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22373d0
    auto* row = new GovernorReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetReplacesGovernorType(query->GetText(1));
    row->SetUniqueGovernorType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
