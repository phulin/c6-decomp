#include "GameCore/Definition/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2281f10
const char * Adjacency_YieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2281f50
void Adjacency_YieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference) {
    adjacency_YieldChange->SetDistrictReference(districtReference);
}

} // namespace GameCore::Definition
