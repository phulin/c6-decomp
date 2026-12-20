#include "GameCore/Definition/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c940
const char * DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticActions as T1 "
           "inner join DiplomaticStateActions as T2 on T2.DiplomaticActionType = T1.DiplomaticActionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c970
void DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * row, const GameCore::Definition::DiplomaticAction * value) {
    row->SetDiplomaticActionReference(value);
}

} // namespace GameCore::Definition
