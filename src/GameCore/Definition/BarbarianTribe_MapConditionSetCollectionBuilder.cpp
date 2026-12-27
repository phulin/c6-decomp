#include "GameCore/Definition/BarbarianTribe_MapConditionSetCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "au/GameCore/Definition/BarbarianTribe_MapConditionSetCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eabc0
GameCore::Definition::BarbarianTribe_MapConditionSet * BarbarianTribe_MapConditionSetCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222b50
    auto* row = new BarbarianTribe_MapConditionSet();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMapConditionSetType(query->GetText(1));
    row->SetPriority(query->GetInt(2));
    row->SetTest(query->GetText(3));
    row->SetTribeType(query->GetText(4));
    return row;
}





} // namespace GameCore::Definition
