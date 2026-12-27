#include <utility>
#include "GameCore/Definition/DistrictProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ee80
const char * DistrictProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.PrereqDistrict "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228eec0
void DistrictProjectCollectionPropertyBuilder::AssignProperty(District * district, ProjectReferenceCollection && projectCollection) {
    district->SetProjectCollection(std::move(projectCollection));
}

} // namespace GameCore::Definition
