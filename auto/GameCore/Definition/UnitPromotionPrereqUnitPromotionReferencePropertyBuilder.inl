#pragma once
#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"
namespace GameCore::Definition {
inline const char * UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionPrereqs as T2 on T2.UnitPromotion = T1.UnitPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitPromotionPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * row, const GameCore::Definition::UnitPromotion * value) {
    row->SetUnitPromotionReference(value);
}
}
