#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "au/GameCore/Definition/Government_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb320
GameCore::Definition::Government_XP2 * Government_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22367f0
    auto* row = new Government_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFavor(query->GetInt(1));
    row->SetGovernmentType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
