#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "au/GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.cpp.h"

namespace GameCore::Definition {







} // namespace GameCore::Definition

namespace GameCore::Definition {

GameCore::Definition::BarbarianTribe_ExtraUnit * BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222910
    auto* row = new BarbarianTribe_ExtraUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumber(query->GetInt(1));
    row->SetTribeType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
