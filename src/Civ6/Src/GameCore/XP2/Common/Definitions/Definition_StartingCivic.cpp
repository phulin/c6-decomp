#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/StartingCivicCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189e0
GameCore::Definition::StartingCivic * StartingCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226fa70
    auto* row = new StartingCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
