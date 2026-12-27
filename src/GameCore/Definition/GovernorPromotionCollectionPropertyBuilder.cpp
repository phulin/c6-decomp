#include <utility>
#include "GameCore/Definition/GovernorPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294f00
const char * GovernorPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionSets as T2 on T2.GovernorPromotion = T1.GovernorPromotionType "
           "inner join Governors as T3 on T3.GovernorType = T2.GovernorType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2294fc0
void GovernorPromotionCollectionPropertyBuilder::AssignProperty(Governor * governor, GovernorPromotionReferenceCollection && promotionCollection) {
    governor->SetPromotionCollection(std::move(promotionCollection));
}

} // namespace GameCore::Definition
