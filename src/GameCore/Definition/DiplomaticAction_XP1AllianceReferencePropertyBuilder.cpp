#include "GameCore/Definition/DiplomaticAction_XP1AllianceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c060
const char * DiplomaticAction_XP1AllianceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Alliances as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.AllianceType = T1.AllianceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c0a0
void DiplomaticAction_XP1AllianceReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * row, const GameCore::Definition::Alliance * value) {
    row->SetAllianceReference(value);
}

} // namespace GameCore::Definition
