#include "GameCore/Definition/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_valid_resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298e50
const char* Improvement_ValidResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidResources as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298e80
void Improvement_ValidResourceImprovementReferencePropertyBuilder::AssignProperty(
    Improvement_ValidResource* row, const Improvement* value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
