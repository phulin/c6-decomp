#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "au/GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe1a0
GameCore::Definition::GreatWork_ValidSubType * GreatWork_ValidSubTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22393d0
    auto* row = new GreatWork_ValidSubType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkObjectType(query->GetText(1));
    row->SetGreatWorkSlotType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
