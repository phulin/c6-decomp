#include "GameCore/Definition/UnitPromotionPromotionClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325270
const char * UnitPromotionPromotionClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionClasses as T1 "
           "inner join UnitPromotions as T2 on T2.PromotionClass = T1.PromotionClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2325280
void UnitPromotionPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion * row, const GameCore::Definition::UnitPromotionClass * value) {
    row->SetPromotionClassReference(value);
}

} // namespace GameCore::Definition
