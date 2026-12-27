#pragma once
#include "GameCore/Definition/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
namespace GameCore::Definition {
inline const char * CivilizationLevelDiplomaticStartCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStartStates as T1 "
           "inner join CivilizationLevels as T2 on T2.CivilizationLevelType = T1.PlayerCivLevel "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationLevelDiplomaticStartCollectionPropertyBuilder::AssignProperty(CivilizationLevel * civilizationLevel, DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    civilizationLevel->SetDiplomaticStartCollection(std::move(diplomaticStartCollection));
}
}
