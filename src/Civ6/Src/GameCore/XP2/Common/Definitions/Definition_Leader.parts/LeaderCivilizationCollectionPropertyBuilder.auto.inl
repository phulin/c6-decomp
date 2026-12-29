#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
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
