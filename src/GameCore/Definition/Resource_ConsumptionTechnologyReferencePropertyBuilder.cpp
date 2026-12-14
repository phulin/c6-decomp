#include "GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Resources.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23204f0
const char* Resource_ConsumptionTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resource_Consumption as T2 on T2.ObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320500
void Resource_ConsumptionTechnologyReferencePropertyBuilder::AssignProperty(
    Resource_Consumption* row, const Technology* value) {
    row->SetTechnologyReference(value ? std::optional{GameCore::Definition::reference_index(value)} : std::nullopt);
}

} // namespace GameCore::Definition
