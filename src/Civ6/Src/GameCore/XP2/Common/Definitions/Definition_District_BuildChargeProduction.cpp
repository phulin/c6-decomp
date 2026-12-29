#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/District_BuildChargeProduction.cpp.h"
#include "au/GameCore/Definition/District_BuildChargeProductionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f55b0
GameCore::Definition::District_BuildChargeProduction * District_BuildChargeProductionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230390
    auto* row = new District_BuildChargeProduction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetPercentProductionPerCharge(query->GetInt(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
