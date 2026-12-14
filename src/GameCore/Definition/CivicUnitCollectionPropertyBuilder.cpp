#include "GameCore/Definition/CivicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22895c0
const char* CivicUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22895d0
void CivicUnitCollectionPropertyBuilder::AssignProperty(
    Civic* row, UnitReferenceCollection&& value) {
    row->SetUnitCollection(std::move(value));
}

} // namespace GameCore::Definition
