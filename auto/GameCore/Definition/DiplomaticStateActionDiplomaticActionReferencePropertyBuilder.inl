#pragma once
#include "GameCore/Definition/DiplomaticStateActionDiplomaticActionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticActions as T1 "
           "inner join DiplomaticStateActions as T2 on T2.DiplomaticActionType = T1.DiplomaticActionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticStateActionDiplomaticActionReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * row, const GameCore::Definition::DiplomaticAction * value) {
    row->SetDiplomaticActionReference(value);
}
}
