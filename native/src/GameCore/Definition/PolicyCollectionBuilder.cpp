#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22056d0
const char * PolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies";
}

// Linux XP2 RVA 0x22056e0
const char * PolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ExplicitUnlock, GovernmentSlotType, Name, PolicyType, PrereqCivic, "
           "PrereqTech, RequiresGovernmentUnlock FROM Policies ORDER BY rowid";
}

} // namespace GameCore::Definition
