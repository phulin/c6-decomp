#include "GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "au/GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22007c0
GameCore::Definition::Improvement_ValidBuildUnit * Improvement_ValidBuildUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c950
    auto* row = new Improvement_ValidBuildUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsConsumesCharge(query->GetBool(1));
    row->SetImprovementType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    row->SetIsValidRepairOnly(query->GetBool(4));
    return row;
}





} // namespace GameCore::Definition
