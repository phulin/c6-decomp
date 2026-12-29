#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/GovernorPromotionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionSets as T2 on T2.GovernorPromotion = T1.GovernorPromotionType "
           "inner join Governors as T3 on T3.GovernorType = T2.GovernorType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernorPromotionCollectionPropertyBuilder::AssignProperty(Governor * governor, GovernorPromotionReferenceCollection && promotionCollection) {
    governor->SetPromotionCollection(std::move(promotionCollection));
}
}
