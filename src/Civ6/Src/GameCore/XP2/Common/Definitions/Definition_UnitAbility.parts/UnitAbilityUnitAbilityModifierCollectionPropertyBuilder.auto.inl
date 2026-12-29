#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityUnitAbilityModifierCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
namespace GameCore::Definition {
inline const char * UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAbilityModifiers as T1 "
           "inner join UnitAbilities as T2 on T2.UnitAbilityType = T1.UnitAbilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::AssignProperty(UnitAbility * unitAbility, UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    unitAbility->SetUnitAbilityModifierCollection(std::move(unitAbilityModifierCollection));
}
}
