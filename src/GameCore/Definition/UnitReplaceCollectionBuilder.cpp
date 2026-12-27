#include "GameCore/Definition/UnitReplaceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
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
