#include <utility>
#include "GameCore/Definition/UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324ee0
const char * UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionPrereqs as T1 "
           "inner join UnitPromotions as T2 on T2.UnitPromotionType = T1.UnitPromotion "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324f80
void UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::AssignProperty(UnitPromotion * unitPromotion, UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    unitPromotion->SetPrereqUnitPromotionCollection(std::move(prereqUnitPromotionCollection));
}

} // namespace GameCore::Definition
