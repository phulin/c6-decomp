#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
#include "GameCore/Definition/Defeat.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f00
const char * DefeatCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Defeats";
}

// Linux XP2 RVA 0x21f1f10
const char * DefeatCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, DefeatType, EnabledByDefault, Global, Name, OneMoreTurn, RequirementSetId FROM "
           "Defeats ORDER BY rowid";
}

} // namespace GameCore::Definition
