#include "GameCore/Definition/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22993d0
const char * LeaderInheritLeaderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join Leaders as T2 on T2.InheritFrom = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22993e0
void LeaderInheritLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::Leader * row, const GameCore::Definition::Leader * value) {
    row->SetInheritLeaderReference(value);
}

} // namespace GameCore::Definition
