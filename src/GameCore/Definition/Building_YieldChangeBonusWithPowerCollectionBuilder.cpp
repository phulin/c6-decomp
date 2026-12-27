#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "au/GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee800
GameCore::Definition::Building_YieldChangeBonusWithPower * Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227e20
    auto* row = new Building_YieldChangeBonusWithPower();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
