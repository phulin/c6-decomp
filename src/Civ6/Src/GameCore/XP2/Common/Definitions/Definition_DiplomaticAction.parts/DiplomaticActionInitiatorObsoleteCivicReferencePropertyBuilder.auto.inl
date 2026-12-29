#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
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
