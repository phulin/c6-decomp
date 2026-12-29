#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/BoostNameCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec5b0
GameCore::Definition::BoostName * BoostNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22245e0
    auto* row = new BoostName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBoostType(query->GetText(1));
    row->SetBoostValue(query->GetInt(2));
    return row;
}

} // namespace GameCore::Definition
