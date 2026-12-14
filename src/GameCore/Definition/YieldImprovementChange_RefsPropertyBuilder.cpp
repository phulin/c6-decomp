#include "GameCore/Definition/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325840
const char* YieldImprovementChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_BonusYieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325850
void YieldImprovementChange_RefsPropertyBuilder::AssignProperty(
    Yield* row, Improvement_BonusYieldChangeReferenceCollection&& value) {
    row->SetImprovementChange_Refs(std::move(value));
}

} // namespace GameCore::Definition
