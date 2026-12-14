#include "GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/project_yield_conversion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229be20
const char* Project_YieldConversionProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_YieldConversions as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229be50
void Project_YieldConversionProjectReferencePropertyBuilder::AssignProperty(
    Project_YieldConversion* row, const Project* value) {
    row->SetProjectReference(value);
}

} // namespace GameCore::Definition
