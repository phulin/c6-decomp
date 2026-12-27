#pragma once
#include "GameCore/Definition/EraCivicCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
namespace GameCore::Definition {
inline const char * EraCivicCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraCivicCollectionReferencePropertyBuilder::AssignProperty(Era * era, CivicReferenceCollection && civicCollectionReference) {
    era->SetCivicCollectionReference(std::move(civicCollectionReference));
}
}
