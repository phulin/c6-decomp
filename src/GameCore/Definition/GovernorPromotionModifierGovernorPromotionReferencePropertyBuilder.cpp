#include "GameCore/Definition/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/governor_promotion_modifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295a50
const char* GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionModifiers as T2 on T2.GovernorPromotionType = T1.GovernorPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2295a90
void GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::AssignProperty(
    GovernorPromotionModifier* row, const GovernorPromotion* value) {
    row->SetGovernorPromotionReference(value);
}

} // namespace GameCore::Definition
