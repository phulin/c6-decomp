#include "GameCore/Definition/CivicPolicyCollectionPropertyBuilder.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288ba0
const char* CivicPolicyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2288be0
void CivicPolicyCollectionPropertyBuilder::AssignProperty(
    Civic* row, PolicyReferenceCollection&& value) {
    row->SetPolicyCollection(std::move(value));
}

} // namespace GameCore::Definition
