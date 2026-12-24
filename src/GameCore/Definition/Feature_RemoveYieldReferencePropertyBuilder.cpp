#include "GameCore/Definition/Feature_RemoveYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22939d0
const char * Feature_RemoveYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_Removes as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22939e0
void Feature_RemoveYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
