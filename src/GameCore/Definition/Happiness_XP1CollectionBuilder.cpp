#include "GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "au/GameCore/Definition/Happiness_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe6c0
GameCore::Definition::Happiness_XP1 * Happiness_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22398c0
    auto* row = new Happiness_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHappinessType(query->GetText(1));
    row->SetIdentityPerTurnChange(query->GetInt(2));
    return row;
}





} // namespace GameCore::Definition
