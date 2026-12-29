#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicPrereqCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * CivicPrereqCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivicPrereqs as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.Civic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicPrereqCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection) {
    civic->SetPrereqCivicCollection(std::move(prereqCivicCollection));
}
}
