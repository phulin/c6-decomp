#pragma once
#include "GameCore/Definition/UnitTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Units as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
