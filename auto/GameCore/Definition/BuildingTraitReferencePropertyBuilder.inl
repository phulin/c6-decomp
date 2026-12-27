#pragma once
#include "GameCore/Definition/BuildingTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Trait.hpp"
namespace GameCore::Definition {
inline const char * BuildingTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Buildings as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
