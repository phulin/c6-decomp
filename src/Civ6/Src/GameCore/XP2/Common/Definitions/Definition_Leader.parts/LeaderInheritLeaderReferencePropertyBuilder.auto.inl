#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
namespace GameCore::Definition {
inline const char * LeaderInheritLeaderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join Leaders as T2 on T2.InheritFrom = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void LeaderInheritLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::Leader * row, const GameCore::Definition::Leader * value) {
    row->SetInheritLeaderReference(value);
}
}
