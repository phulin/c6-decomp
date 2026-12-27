#include <utility>
#include "GameCore/Definition/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321f30
const char * TechnologyDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2321f40
void TechnologyDistrictCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, DistrictReferenceCollection && districtCollectionReference) {
    technology->SetDistrictCollectionReference(std::move(districtCollectionReference));
}

} // namespace GameCore::Definition
