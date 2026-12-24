#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitAbilityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAbility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c2a0
GameCore::Definition::UnitAbility * UnitAbilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275210
    auto* row = new UnitAbility();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsInactive(query->GetBool(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(3));
    }
    row->SetIsPermanent(query->GetBool(4));
    row->SetIsShowFloatTextWhenEarned(query->GetBool(5));
    row->SetUnitAbilityType(query->GetText(6));
    return row;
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
