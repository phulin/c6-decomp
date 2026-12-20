#include <utility>
#include "GameCore/Definition/CivicDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22880f0
const char * CivicDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2288130
void CivicDistrictCollectionReferencePropertyBuilder::AssignProperty(Civic * civic, DistrictReferenceCollection && districtCollectionReference) {
    civic->SetDistrictCollectionReference(std::move(districtCollectionReference));
}

} // namespace GameCore::Definition
