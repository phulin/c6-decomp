#include "GameCore/Definition/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321f30
const char* TechnologyDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2321f40
void TechnologyDistrictCollectionReferencePropertyBuilder::AssignProperty(
    Technology* row, DistrictReferenceCollection&& value) {
    row->SetDistrictCollectionReference(std::move(value));
}

} // namespace GameCore::Definition
