#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "au/GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc80
GameCore::Definition::GreatWorkSlotType * GreatWorkSlotTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239280
    auto* row = new GreatWorkSlotType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkSlotType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
