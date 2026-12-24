#include <utility>
#include "GameCore/Definition/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22959c0
const char * GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionPrereqs as T2 on T2.PrereqGovernorPromotion = T1.GovernorPromotionType "
           "inner join GovernorPromotions as T3 on T3.GovernorPromotionType = T2.GovernorPromotionType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22959d0
void GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::AssignProperty(GovernorPromotion * governorPromotion, GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    governorPromotion->SetPrereqGovernorPromotions(std::move(prereqGovernorPromotions));
}

} // namespace GameCore::Definition
