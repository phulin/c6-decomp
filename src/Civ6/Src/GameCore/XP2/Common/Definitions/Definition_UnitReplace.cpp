#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/UnitReplaceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ded0
GameCore::Definition::UnitReplace * UnitReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276a30
    auto* row = new UnitReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueUnitType(query->GetText(1));
    row->SetReplacesUnitType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
