#pragma once
#include "GameCore/Definition/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join DiplomaticActions as T2 on T2.InitiatorObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * row, const GameCore::Definition::Civic * value) {
    row->SetInitiatorObsoleteCivicReference(value);
}
}
