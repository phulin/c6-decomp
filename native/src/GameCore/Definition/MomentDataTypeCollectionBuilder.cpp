#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentDataType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203160
const char * MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentDataTypes";
}

// Linux XP2 RVA 0x2203170
const char * MomentDataTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentDataType, Name FROM MomentDataTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
