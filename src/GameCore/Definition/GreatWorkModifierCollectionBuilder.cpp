#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "au/GameCore/Definition/GreatWorkModifierCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd9a0
GameCore::Definition::GreatWorkModifier * GreatWorkModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238f20
    auto* row = new GreatWorkModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetModifierID(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
