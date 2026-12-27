#include "GameCore/Definition/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228cb00
const char * DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.OpponentCivilizationLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228cb10
void DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetOpponentCivLevelReference(value);
}

} // namespace GameCore::Definition
