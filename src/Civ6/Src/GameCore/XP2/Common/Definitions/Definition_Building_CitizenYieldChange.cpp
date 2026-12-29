#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edc00
GameCore::Definition::Building_CitizenYieldChange * Building_CitizenYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226f30
    auto* row = new Building_CitizenYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
