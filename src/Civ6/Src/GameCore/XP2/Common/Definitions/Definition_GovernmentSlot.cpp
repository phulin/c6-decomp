#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GovernmentSlotCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21faf90
GameCore::Definition::GovernmentSlot * GovernmentSlotCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236350
    auto* row = new GovernmentSlot();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowsAnyPolicy(query->GetBool(1));
    row->SetGovernmentSlotType(query->GetText(2));
    row->SetName(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
