#include "GameCore/Definition/DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Trait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228cd60
const char * DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join DiplomaticVisibilitySources_XP1 as T2 on T2.TradePostTrait = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228cda0
void DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * row, const GameCore::Definition::Trait * value) {
    row->SetTradePostTraitReference(value);
}

} // namespace GameCore::Definition
