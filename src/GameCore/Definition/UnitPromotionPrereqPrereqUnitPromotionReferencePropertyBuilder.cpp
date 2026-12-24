#include "GameCore/Definition/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325640
const char * UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionPrereqs as T2 on T2.PrereqUnitPromotion = T1.UnitPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2325650
void UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * row, const GameCore::Definition::UnitPromotion * value) {
    row->SetPrereqUnitPromotionReference(value);
}

} // namespace GameCore::Definition
