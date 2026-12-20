#include <utility>
#include "GameCore/Definition/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284660
const char * BuildingCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_CitizenYieldChanges as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22846f0
void BuildingCitizenYieldChangesReferencePropertyBuilder::AssignProperty(Building * building, Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    building->SetCitizenYieldChangesReference(std::move(citizenYieldChangesReference));
}

} // namespace GameCore::Definition
