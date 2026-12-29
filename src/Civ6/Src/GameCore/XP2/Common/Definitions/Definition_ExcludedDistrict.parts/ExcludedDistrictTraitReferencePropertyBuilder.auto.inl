#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.parts/ExcludedDistrictTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
namespace GameCore::Definition {
inline const char * ExcludedDistrictTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedDistricts as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ExcludedDistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedDistrict * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
