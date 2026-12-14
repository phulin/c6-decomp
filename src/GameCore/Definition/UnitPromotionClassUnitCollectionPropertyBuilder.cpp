#include "GameCore/Definition/UnitPromotionClassUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/unit_promotion_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325610
const char* UnitPromotionClassUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325620
void UnitPromotionClassUnitCollectionPropertyBuilder::AssignProperty(
    UnitPromotionClass* row, UnitReferenceCollection&& value) {
    row->SetUnitCollection(std::move(value));
}

} // namespace GameCore::Definition
