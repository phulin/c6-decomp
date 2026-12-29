#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggers_RequiredState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3ef0
GameCore::Definition::DiplomaticTriggers_RequiredState * DiplomaticTriggers_RequiredStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222da20
    auto* row = new DiplomaticTriggers_RequiredState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRequiredState(query->GetText(1));
    row->SetTriggerType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
