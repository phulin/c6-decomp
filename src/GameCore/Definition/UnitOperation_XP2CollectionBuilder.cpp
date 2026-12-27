#include "GameCore/Definition/UnitOperation_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "au/GameCore/Definition/UnitOperation_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d860
GameCore::Definition::UnitOperation_XP2 * UnitOperation_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276150
    auto* row = new UnitOperation_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2Production(query->GetInt(1));
    row->SetIsIsDisabled(query->GetBool(2));
    row->SetOperationType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
