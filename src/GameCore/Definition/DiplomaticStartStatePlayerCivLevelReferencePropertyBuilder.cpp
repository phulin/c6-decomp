#include "GameCore/Definition/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c1c0
const char * DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticStartStates as T2 on T2.PlayerCivLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c1d0
void DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetPlayerCivLevelReference(value);
}

} // namespace GameCore::Definition
