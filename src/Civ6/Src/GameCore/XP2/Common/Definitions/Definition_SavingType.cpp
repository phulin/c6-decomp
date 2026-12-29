#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
