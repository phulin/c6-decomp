#include "GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"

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

// Linux XP2 RVA 0x22008a0
const char * Improvement_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidBuildUnits";
}

// Linux XP2 RVA 0x22008b0
const char * Improvement_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConsumesCharge, ImprovementType, UnitType, ValidRepairOnly FROM "
           "Improvement_ValidBuildUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
