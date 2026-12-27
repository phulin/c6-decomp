#pragma once
#include "GameCore/Definition/EraTechCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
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
