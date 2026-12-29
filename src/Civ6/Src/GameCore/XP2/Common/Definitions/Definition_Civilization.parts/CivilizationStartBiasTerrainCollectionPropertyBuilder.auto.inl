#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
namespace GameCore::Definition {
inline const char * CivilizationStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasTerrains as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationStartBiasTerrainCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    civilization->SetStartBiasTerrainCollection(std::move(startBiasTerrainCollection));
}
}
