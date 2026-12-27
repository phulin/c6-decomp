#include <utility>
#include "GameCore/Definition/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f1a0
const char * DistrictReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.ReplacesDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f230
void DistrictReplacedByCollectionPropertyBuilder::AssignProperty(District * district, DistrictReplaceReferenceCollection && replacedByCollection) {
    district->SetReplacedByCollection(std::move(replacedByCollection));
}

} // namespace GameCore::Definition
