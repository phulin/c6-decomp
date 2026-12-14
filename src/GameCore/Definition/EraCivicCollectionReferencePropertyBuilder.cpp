#include "GameCore/Definition/EraCivicCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2290fd0
const char* EraCivicCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2291010
void EraCivicCollectionReferencePropertyBuilder::AssignProperty(
    Era* row, CivicReferenceCollection&& value) {
    row->SetCivicCollectionReference(std::move(value));
}

} // namespace GameCore::Definition
