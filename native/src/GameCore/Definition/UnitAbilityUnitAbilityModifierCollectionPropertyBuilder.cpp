#include <utility>
#include "GameCore/Definition/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324990
const char * UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAbilityModifiers as T1 "
           "inner join UnitAbilities as T2 on T2.UnitAbilityType = T1.UnitAbilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324a30
void UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::AssignProperty(UnitAbility * unitAbility, UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    unitAbility->SetUnitAbilityModifierCollection(std::move(unitAbilityModifierCollection));
}

} // namespace GameCore::Definition
