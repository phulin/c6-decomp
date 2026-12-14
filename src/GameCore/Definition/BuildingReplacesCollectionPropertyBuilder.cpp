#include "GameCore/Definition/BuildingReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2285c20
const char* BuildingReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BuildingReplaces as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.CivUniqueBuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2285c30
void BuildingReplacesCollectionPropertyBuilder::AssignProperty(
    Building* row, BuildingReplaceReferenceCollection&& value) {
    row->SetReplacesCollection(std::move(value));
}

} // namespace GameCore::Definition
