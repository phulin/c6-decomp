#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicObsoleteCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * CivicObsoleteCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.ObsoleteCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicObsoleteCivicCollectionPropertyBuilder::AssignProperty(Civic * civic, UnitReferenceCollection && obsoleteCivicCollection) {
    civic->SetObsoleteCivicCollection(std::move(obsoleteCivicCollection));
}
}
