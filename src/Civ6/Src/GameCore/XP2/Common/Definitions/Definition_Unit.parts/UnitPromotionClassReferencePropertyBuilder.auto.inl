#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
namespace GameCore::Definition {
inline const char * UnitPromotionClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionClasses as T1 "
           "inner join Units as T2 on T2.PromotionClass = T1.PromotionClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::UnitPromotionClass * value) {
    row->SetPromotionClassReference(value);
}
}
