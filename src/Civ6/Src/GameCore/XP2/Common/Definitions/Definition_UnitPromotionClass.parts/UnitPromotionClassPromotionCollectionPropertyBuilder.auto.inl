#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
namespace GameCore::Definition {
inline const char * UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(UnitPromotionClass * unitPromotionClass, UnitPromotionReferenceCollection && promotionCollection) {
    unitPromotionClass->SetPromotionCollection(std::move(promotionCollection));
}
}
