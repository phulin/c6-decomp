#include "GameCore/Definition/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/unit_promotion_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23252a0
const char* UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325330
void UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(
    UnitPromotionClass* row, UnitPromotionReferenceCollection&& value) {
    row->SetPromotionCollection(std::move(value));
}

} // namespace GameCore::Definition
