#pragma once
#include "GameCore/Definition/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
namespace GameCore::Definition {
inline const char * UnitPromotionClassUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitPromotionClassUnitCollectionPropertyBuilder::AssignProperty(UnitPromotionClass * unitPromotionClass, UnitReferenceCollection && unitCollection) {
    unitPromotionClass->SetUnitCollection(std::move(unitCollection));
}
}
