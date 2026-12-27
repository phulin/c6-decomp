#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "au/GameCore/Definition/SavingTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216f00
GameCore::Definition::SavingType * SavingTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dbc0
    auto* row = new SavingType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSavingType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
