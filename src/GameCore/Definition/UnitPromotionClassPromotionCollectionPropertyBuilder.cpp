#include <utility>
#include "GameCore/Definition/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23252a0
const char * UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325330
void UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(UnitPromotionClass * unitPromotionClass, UnitPromotionReferenceCollection && promotionCollection) {
    unitPromotionClass->SetPromotionCollection(std::move(promotionCollection));
}

} // namespace GameCore::Definition
