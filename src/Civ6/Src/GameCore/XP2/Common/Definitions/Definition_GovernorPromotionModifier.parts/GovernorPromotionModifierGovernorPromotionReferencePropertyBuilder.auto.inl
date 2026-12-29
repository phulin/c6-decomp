#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.parts/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
namespace GameCore::Definition {
inline const char * GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionModifiers as T2 on T2.GovernorPromotionType = T1.GovernorPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionModifier * row, const GameCore::Definition::GovernorPromotion * value) {
    row->SetGovernorPromotionReference(value);
}
}
