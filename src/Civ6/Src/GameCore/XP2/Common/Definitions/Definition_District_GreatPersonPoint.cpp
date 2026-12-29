#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/District_GreatPersonPointCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5970
GameCore::Definition::District_GreatPersonPoint * District_GreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230910
    auto* row = new District_GreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetGreatPersonClassType(query->GetText(2));
    row->SetPointsPerTurn(query->GetInt(3));
    return row;
}

} // namespace GameCore::Definition
