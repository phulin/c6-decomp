#include "GameCore/Definition/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b420
const char * ProjectVisualBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects as T2 on T2.VisualBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b430
void ProjectVisualBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Building * value) {
    row->SetVisualBuildingReference(value);
}

} // namespace GameCore::Definition
