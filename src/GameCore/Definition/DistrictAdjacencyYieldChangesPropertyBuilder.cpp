#include "GameCore/Definition/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"

#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228d570
const char* DistrictAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_Adjacencies as T1 inner join Districts as T2 "
           "on T2.DistrictType = T1.DistrictType where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228d600
void DistrictAdjacencyYieldChangesPropertyBuilder::AssignProperty(
    District* district, District_AdjacencyReferenceCollection&& values) {
    district->SetAdjacencyYieldChanges(std::move(values));
}

} // namespace GameCore::Definition
