#include "GameCore/Definition/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298e50
const char * Improvement_ValidResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidResources as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298e80
void Improvement_ValidResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
