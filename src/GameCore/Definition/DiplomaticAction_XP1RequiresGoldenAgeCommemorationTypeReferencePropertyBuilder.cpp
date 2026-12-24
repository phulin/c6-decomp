#include "GameCore/Definition/DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c0c0
const char * DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationTypes as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.RequiresGoldenAgeCommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c0d0
void DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * row, const GameCore::Definition::CommemorationType * value) {
    row->SetRequiresGoldenAgeCommemorationTypeReference(value);
}

} // namespace GameCore::Definition
