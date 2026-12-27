#pragma once
#include "GameCore/Definition/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/Trait.hpp"
namespace GameCore::Definition {
inline const char * ExcludedGreatPersonClassTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedGreatPersonClasses as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ExcludedGreatPersonClassTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
