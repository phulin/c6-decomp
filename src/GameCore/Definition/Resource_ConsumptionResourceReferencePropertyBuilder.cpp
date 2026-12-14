#include "GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23204b0
const char* Resource_ConsumptionResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_Consumption as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// XP2 pending 0x23204d0
void Resource_ConsumptionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23204d0: jmp    1f2f6f0 <GameCore::Definition::Resource_Consumption::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x23204d0);
}

} // namespace GameCore::Definition
