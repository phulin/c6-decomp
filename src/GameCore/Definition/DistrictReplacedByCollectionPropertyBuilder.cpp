#include "GameCore/Definition/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f1a0
const char* DistrictReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.ReplacesDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f230
void DistrictReplacedByCollectionPropertyBuilder::AssignProperty(
    District* row, DistrictReplaceReferenceCollection&& value) {
    row->SetReplacedByCollection(std::move(value));
}

} // namespace GameCore::Definition
