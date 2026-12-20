#include "GameCore/Definition/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c140
const char * DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticStartStates as T2 on T2.OpponentCivLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c1a0
void DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetOpponentCivLevelReference(value);
}

} // namespace GameCore::Definition
