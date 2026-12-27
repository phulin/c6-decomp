#pragma once
#include "GameCore/Definition/DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticActions as T2 on T2.InitiatorPrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Technology * value) {
    row->SetInitiatorPrereqTechReference(value);
}
}
