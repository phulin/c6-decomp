#include "GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "au/GameCore/Definition/GovernorModifiersCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb880
GameCore::Definition::GovernorModifiers * GovernorModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236c60
    auto* row = new GovernorModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
