#pragma once
#include "GameCore/Definition/DistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Trait.hpp"
namespace GameCore::Definition {
inline const char * DistrictTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Districts as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
