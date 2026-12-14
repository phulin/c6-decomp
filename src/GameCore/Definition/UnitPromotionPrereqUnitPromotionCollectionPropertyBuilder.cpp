#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/unit_promotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324ee0
const char* UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionPrereqs as T1 "
           "inner join UnitPromotions as T2 on T2.UnitPromotionType = T1.UnitPromotion "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324f80
void UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::AssignProperty(
    UnitPromotion* row, UnitPromotionPrereqReferenceCollection&& value) {
    row->SetPrereqUnitPromotionCollection(std::move(value));
}

} // namespace GameCore::Definition
