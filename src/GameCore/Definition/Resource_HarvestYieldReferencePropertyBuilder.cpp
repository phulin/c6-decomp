#include "GameCore/Definition/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320550
const char * Resource_HarvestYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_Harvests as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320560
void Resource_HarvestYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
