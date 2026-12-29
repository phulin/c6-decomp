#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionPrereqs as T2 on T2.PrereqGovernorPromotion = T1.GovernorPromotionType "
           "inner join GovernorPromotions as T3 on T3.GovernorPromotionType = T2.GovernorPromotionType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::AssignProperty(GovernorPromotion * governorPromotion, GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    governorPromotion->SetPrereqGovernorPromotions(std::move(prereqGovernorPromotions));
}
}
