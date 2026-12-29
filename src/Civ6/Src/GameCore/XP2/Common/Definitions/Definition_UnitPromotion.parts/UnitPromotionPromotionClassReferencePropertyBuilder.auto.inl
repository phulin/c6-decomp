#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
namespace GameCore::Definition {
inline const char * UnitPromotionPromotionClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionClasses as T1 "
           "inner join UnitPromotions as T2 on T2.PromotionClass = T1.PromotionClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitPromotionPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion * row, const GameCore::Definition::UnitPromotionClass * value) {
    row->SetPromotionClassReference(value);
}
}
