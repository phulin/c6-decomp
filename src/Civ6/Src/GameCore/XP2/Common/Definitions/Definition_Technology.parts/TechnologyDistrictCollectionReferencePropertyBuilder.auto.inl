#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * TechnologyDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyDistrictCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, DistrictReferenceCollection && districtCollectionReference) {
    technology->SetDistrictCollectionReference(std::move(districtCollectionReference));
}
}
