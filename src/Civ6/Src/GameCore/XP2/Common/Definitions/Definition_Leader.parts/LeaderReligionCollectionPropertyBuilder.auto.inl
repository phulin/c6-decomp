#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderReligionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
namespace GameCore::Definition {
inline const char * LeaderReligionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Religions as T1 "
           "inner join FavoredReligions as T2 on T2.ReligionType = T1.ReligionType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void LeaderReligionCollectionPropertyBuilder::AssignProperty(Leader * leader, ReligionReferenceCollection && religionCollection) {
    leader->SetReligionCollection(std::move(religionCollection));
}
}
