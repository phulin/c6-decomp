#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Project_YieldConversionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207440
GameCore::Definition::Project_YieldConversion * Project_YieldConversionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243df0
    auto* row = new Project_YieldConversion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPercentOfProductionRate(query->GetInt(1));
    row->SetProjectType(query->GetText(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
