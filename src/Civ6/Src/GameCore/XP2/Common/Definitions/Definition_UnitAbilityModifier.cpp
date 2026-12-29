#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c460
GameCore::Definition::UnitAbilityModifier * UnitAbilityModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275410
    auto* row = new UnitAbilityModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetUnitAbilityType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c420
void UnitAbilityModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x221c440
void UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
    } else {
        m_UnitAbilityType.Empty();
    }
}

// Linux XP2 RVA 0x221c500
const char * UnitAbilityModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAbilityModifiers";
}

// Linux XP2 RVA 0x221c510
const char * UnitAbilityModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, UnitAbilityType FROM UnitAbilityModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
