#include "GameCore/Definition/UnitAbilityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAbility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c2a0
GameCore::Definition::UnitAbility * UnitAbilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitAbility>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsInactive(query->GetBool(2));
    row->SetName(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetIsPermanent(query->GetBool(4));
    row->SetIsShowFloatTextWhenEarned(query->GetBool(5));
    row->SetUnitAbilityType(query->GetText(6));
    return row.release();
}

// Linux XP2 RVA 0x221c400
const char * UnitAbilityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAbilities";
}

// Linux XP2 RVA 0x221c410
const char * UnitAbilityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Inactive, Name, Permanent, ShowFloatTextWhenEarned, UnitAbilityType FROM "
           "UnitAbilities ORDER BY rowid";
}

} // namespace GameCore::Definition
