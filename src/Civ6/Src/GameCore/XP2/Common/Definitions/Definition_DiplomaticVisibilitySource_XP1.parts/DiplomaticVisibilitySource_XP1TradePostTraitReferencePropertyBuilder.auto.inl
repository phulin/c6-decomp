#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join DiplomaticVisibilitySources_XP1 as T2 on T2.TradePostTrait = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * row, const GameCore::Definition::Trait * value) {
    row->SetTradePostTraitReference(value);
}
}
