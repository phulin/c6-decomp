#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionGovernorCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join GovernorPromotionSets as T2 on T2.GovernorType = T1.GovernorType "
           "inner join GovernorPromotions as T3 on T3.GovernorPromotionType = T2.GovernorPromotion "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernorPromotionGovernorCollectionPropertyBuilder::AssignProperty(GovernorPromotion * governorPromotion, GovernorReferenceCollection && governorCollection) {
    governorPromotion->SetGovernorCollection(std::move(governorCollection));
}
}
