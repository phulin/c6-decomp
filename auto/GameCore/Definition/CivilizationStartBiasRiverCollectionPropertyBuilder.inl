#pragma once
#include "GameCore/Definition/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
namespace GameCore::Definition {
inline const char * CivilizationStartBiasRiverCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasRivers as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationStartBiasRiverCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    civilization->SetStartBiasRiverCollection(std::move(startBiasRiverCollection));
}
}
