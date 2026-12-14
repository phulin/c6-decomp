#include "GameCore/Definition/Technology_XP2CollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219bc0
const char* Technology_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies_XP2";
}

// Linux XP2 RVA 0x2219bd0
const char* Technology_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HiddenUntilPrereqComplete, RandomPrereqs, TechnologyType FROM Technologies_XP2 ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
