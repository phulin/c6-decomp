#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Building_BuildChargeProduction.cpp.h"
#include "au/GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edaa0
GameCore::Definition::Building_BuildChargeProduction * Building_BuildChargeProductionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226eb0
    auto* row = new Building_BuildChargeProduction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetPercentProductionPerCharge(query->GetInt(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
