#include <utility>
#include "GameCore/Definition/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325870
const char * YieldResourceChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2325880
void YieldResourceChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    yield->SetResourceChange_Refs(std::move(resourceChange_Refs));
}

} // namespace GameCore::Definition
