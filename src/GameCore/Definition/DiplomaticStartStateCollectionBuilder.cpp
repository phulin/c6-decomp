#include "GameCore/Definition/DiplomaticStartStateCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "au/GameCore/Definition/DiplomaticStartStateCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3310
GameCore::Definition::DiplomaticStartState * DiplomaticStartStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c650
    auto* row = new DiplomaticStartState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticStateType(query->GetText(1));
    row->SetOpponentCivLevel(query->GetText(2));
    row->SetPlayerCivLevel(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
