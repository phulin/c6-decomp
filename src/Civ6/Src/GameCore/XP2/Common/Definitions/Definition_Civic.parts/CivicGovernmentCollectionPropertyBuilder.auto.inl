#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicGovernmentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * CivicGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicGovernmentCollectionPropertyBuilder::AssignProperty(Civic * civic, GovernmentReferenceCollection && governmentCollection) {
    civic->SetGovernmentCollection(std::move(governmentCollection));
}
}
