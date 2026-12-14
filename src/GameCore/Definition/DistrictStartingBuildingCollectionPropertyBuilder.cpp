#include "GameCore/Definition/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f580
const char* DistrictStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f590
void DistrictStartingBuildingCollectionPropertyBuilder::AssignProperty(
    District* row, StartingBuildingReferenceCollection&& value) {
    row->SetStartingBuildingCollection(std::move(value));
}

} // namespace GameCore::Definition
