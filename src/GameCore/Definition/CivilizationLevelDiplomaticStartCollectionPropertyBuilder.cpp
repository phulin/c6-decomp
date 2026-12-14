#include "GameCore/Definition/CivilizationLevelDiplomaticStartCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/civilization_level.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228afb0
const char* CivilizationLevelDiplomaticStartCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStartStates as T1 "
           "inner join CivilizationLevels as T2 on T2.CivilizationLevelType = T1.PlayerCivLevel "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228b070
void CivilizationLevelDiplomaticStartCollectionPropertyBuilder::AssignProperty(
    CivilizationLevel* row, DiplomaticStartStateReferenceCollection&& value) {
    row->SetDiplomaticStartCollection(std::move(value));
}

} // namespace GameCore::Definition
