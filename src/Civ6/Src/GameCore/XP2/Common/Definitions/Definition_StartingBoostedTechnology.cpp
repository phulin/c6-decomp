#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/StartingBoostedTechnologyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218680
GameCore::Definition::StartingBoostedTechnology * StartingBoostedTechnologyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f350
    auto* row = new StartingBoostedTechnology();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEra(query->GetText(1));
    row->SetTechnology(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
