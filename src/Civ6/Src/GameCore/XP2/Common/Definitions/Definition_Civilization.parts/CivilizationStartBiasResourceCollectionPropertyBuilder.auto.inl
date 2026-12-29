#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
namespace GameCore::Definition {
inline const char * CivilizationStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasResources as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationStartBiasResourceCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    civilization->SetStartBiasResourceCollection(std::move(startBiasResourceCollection));
}
}
