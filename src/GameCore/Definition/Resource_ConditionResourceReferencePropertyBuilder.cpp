#include "GameCore/Definition/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320470
const char * Resource_ConditionResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_Conditions as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320490
void Resource_ConditionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Condition * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
