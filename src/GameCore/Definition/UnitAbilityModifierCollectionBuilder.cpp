#include "GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "au/GameCore/Definition/UnitAbilityModifierCollectionBuilder.cpp.h"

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
