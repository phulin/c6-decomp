#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22199c0
const char* TechnologyPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyPrereqs";
}

// Linux XP2 RVA 0x22199d0
const char* TechnologyPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqTech, Technology FROM TechnologyPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
