#pragma once
#include "GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"
namespace GameCore::Definition {
inline const char * LeaderCivilizationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join CivilizationLeaders as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void LeaderCivilizationCollectionPropertyBuilder::AssignProperty(Leader * leader, CivilizationReferenceCollection && civilizationCollection) {
    leader->SetCivilizationCollection(std::move(civilizationCollection));
}
}
