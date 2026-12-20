#include "GameCore/Definition/Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298c90
const char * Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Improvement_ValidAdjacentResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298ca0
void Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
