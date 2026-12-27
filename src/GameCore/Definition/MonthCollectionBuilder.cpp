#include "GameCore/Definition/MonthCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Month.hpp"
#include "au/GameCore/Definition/MonthCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203440
GameCore::Definition::Month * MonthCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f480
    auto* row = new Month();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetMonthType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
