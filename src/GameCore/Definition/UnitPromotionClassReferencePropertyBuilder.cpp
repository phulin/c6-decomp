#include "GameCore/Definition/UnitPromotionClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23244c0
const char * UnitPromotionClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionClasses as T1 "
           "inner join Units as T2 on T2.PromotionClass = T1.PromotionClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23244d0
void UnitPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::UnitPromotionClass * value) {
    row->SetPromotionClassReference(value);
}

} // namespace GameCore::Definition
