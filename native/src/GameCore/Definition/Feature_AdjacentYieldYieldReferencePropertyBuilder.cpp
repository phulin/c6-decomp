#include "GameCore/Definition/Feature_AdjacentYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293930
const char * Feature_AdjacentYieldYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_AdjacentYields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2293960
void Feature_AdjacentYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_AdjacentYield * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
