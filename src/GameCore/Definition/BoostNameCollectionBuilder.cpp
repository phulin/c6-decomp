#include "GameCore/Definition/BoostNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "au/GameCore/Definition/BoostNameCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec5b0
GameCore::Definition::BoostName * BoostNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22245e0
    auto* row = new BoostName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBoostType(query->GetText(1));
    row->SetBoostValue(query->GetInt(2));
    return row;
}





} // namespace GameCore::Definition
