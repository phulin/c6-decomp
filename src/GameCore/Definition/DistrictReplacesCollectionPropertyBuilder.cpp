#include <utility>
#include "GameCore/Definition/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f520
const char * DistrictReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.CivUniqueDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f530
void DistrictReplacesCollectionPropertyBuilder::AssignProperty(District * district, DistrictReplaceReferenceCollection && replacesCollection) {
    district->SetReplacesCollection(std::move(replacesCollection));
}

} // namespace GameCore::Definition
