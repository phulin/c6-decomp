#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
#include "GameCore/Definition/Victory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ef90
const char * VictoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Victories";
}

// Linux XP2 RVA 0x221efa0
const char * VictoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, CriticalPercentage, Description, EnabledByDefault, Icon, Name, OneMoreTurn, "
           "RequirementSetId, RequiresMultipleTeams, VictoryType FROM Victories ORDER BY rowid";
}

} // namespace GameCore::Definition
