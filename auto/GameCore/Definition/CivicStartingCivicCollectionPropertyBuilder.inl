#pragma once
#include "GameCore/Definition/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
namespace GameCore::Definition {
inline const char * CivicStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingCivics as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.Civic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicStartingCivicCollectionPropertyBuilder::AssignProperty(Civic * civic, StartingCivicReferenceCollection && startingCivicCollection) {
    civic->SetStartingCivicCollection(std::move(startingCivicCollection));
}
}
