#pragma once
#include "GameCore/Definition/CivicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
namespace GameCore::Definition {
inline const char * CivicUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicUnitCollectionPropertyBuilder::AssignProperty(Civic * civic, UnitReferenceCollection && unitCollection) {
    civic->SetUnitCollection(std::move(unitCollection));
}
}
