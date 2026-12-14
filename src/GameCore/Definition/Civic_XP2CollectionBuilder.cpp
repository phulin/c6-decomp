#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef910
const char* Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics_XP2";
}

// Linux XP2 RVA 0x21ef920
const char* Civic_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, HiddenUntilPrereqComplete, RandomPrereqs FROM Civics_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
