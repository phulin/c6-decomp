#include <utility>
#include "GameCore/Definition/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295630
const char * GovernorPromotionGovernorCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join GovernorPromotionSets as T2 on T2.GovernorType = T1.GovernorType "
           "inner join GovernorPromotions as T3 on T3.GovernorPromotionType = T2.GovernorPromotion "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22956e0
void GovernorPromotionGovernorCollectionPropertyBuilder::AssignProperty(GovernorPromotion * governorPromotion, GovernorReferenceCollection && governorCollection) {
    governorPromotion->SetGovernorCollection(std::move(governorCollection));
}

} // namespace GameCore::Definition
