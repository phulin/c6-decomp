#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DistrictReplaceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5380
GameCore::Definition::DistrictReplace * DistrictReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222ffb0
    auto* row = new DistrictReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueDistrictType(query->GetText(1));
    row->SetReplacesDistrictType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
