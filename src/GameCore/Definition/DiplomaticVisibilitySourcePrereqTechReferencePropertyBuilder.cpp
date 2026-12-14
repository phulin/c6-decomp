#include "GameCore/Definition/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_visibility_source.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228cd00
const char* DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228cd10
void DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::AssignProperty(
    DiplomaticVisibilitySource* row, const Technology* value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
