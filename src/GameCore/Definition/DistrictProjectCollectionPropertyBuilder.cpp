#include "GameCore/Definition/DistrictProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ee80
const char* DistrictProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.PrereqDistrict "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228eec0
void DistrictProjectCollectionPropertyBuilder::AssignProperty(
    District* row, ProjectReferenceCollection&& value) {
    row->SetProjectCollection(std::move(value));
}

} // namespace GameCore::Definition
