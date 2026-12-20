#include "GameCore/Definition/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321000
const char * StartBiasResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join StartBiasResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321010
void StartBiasResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
