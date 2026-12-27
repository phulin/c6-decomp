#include "GameCore/Definition/Technology_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "au/GameCore/Definition/Technology_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219b00
GameCore::Definition::Technology_XP2 * Technology_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271e70
    auto* row = new Technology_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsHiddenUntilPrereqComplete(query->GetBool(1));
    row->SetIsRandomPrereqs(query->GetBool(2));
    row->SetTechnologyType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
