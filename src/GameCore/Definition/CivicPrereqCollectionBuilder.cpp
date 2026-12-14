#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef6e0
const char* CivicPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicPrereqs";
}

// Linux XP2 RVA 0x21ef6f0
const char* CivicPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, PrereqCivic FROM CivicPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
