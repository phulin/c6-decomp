#include "GameCore/Definition/TechnologyBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321f00
const char* TechnologyBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2321f10
void TechnologyBuildingCollectionReferencePropertyBuilder::AssignProperty(
    Technology* row, BuildingReferenceCollection&& value) {
    row->SetBuildingCollectionReference(std::move(value));
}

} // namespace GameCore::Definition
