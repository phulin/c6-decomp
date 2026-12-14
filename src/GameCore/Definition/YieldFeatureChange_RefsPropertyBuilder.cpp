#include "GameCore/Definition/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325810
const char* YieldFeatureChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325820
void YieldFeatureChange_RefsPropertyBuilder::AssignProperty(
    Yield* row, Feature_YieldChangeReferenceCollection&& value) {
    row->SetFeatureChange_Refs(std::move(value));
}

} // namespace GameCore::Definition
