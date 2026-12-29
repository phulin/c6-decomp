#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
namespace GameCore::Definition {
inline const char * UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionPrereqs as T1 "
           "inner join UnitPromotions as T2 on T2.UnitPromotionType = T1.UnitPromotion "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::AssignProperty(UnitPromotion * unitPromotion, UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    unitPromotion->SetPrereqUnitPromotionCollection(std::move(prereqUnitPromotionCollection));
}
}
