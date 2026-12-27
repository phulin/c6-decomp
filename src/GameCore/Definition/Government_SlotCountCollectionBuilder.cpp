#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "au/GameCore/Definition/Government_SlotCountCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb1e0
GameCore::Definition::Government_SlotCount * Government_SlotCountCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236570
    auto* row = new Government_SlotCount();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentSlotType(query->GetText(1));
    row->SetGovernmentType(query->GetText(2));
    row->SetNumSlots(query->GetInt(3));
    return row;
}





} // namespace GameCore::Definition
