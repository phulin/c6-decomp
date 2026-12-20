#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c7d0
const char * UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiTypes";
}

// Linux XP2 RVA 0x221c7e0
const char * UnitAiTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, Priority, TypeValue FROM UnitAiTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
