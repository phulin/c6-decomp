#include <utility>
#include "GameCore/Definition/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325810
const char * YieldFeatureChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325820
void YieldFeatureChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    yield->SetFeatureChange_Refs(std::move(featureChange_Refs));
}

} // namespace GameCore::Definition
