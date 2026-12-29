#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraTechCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
namespace GameCore::Definition {
inline const char * EraTechCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraTechCollectionReferencePropertyBuilder::AssignProperty(Era * era, TechnologyReferenceCollection && techCollectionReference) {
    era->SetTechCollectionReference(std::move(techCollectionReference));
}
}
