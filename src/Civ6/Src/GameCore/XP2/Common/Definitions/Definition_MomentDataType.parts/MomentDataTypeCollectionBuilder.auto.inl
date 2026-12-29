#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
namespace GameCore::Definition {
inline const char * MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentDataTypes";
}
}
namespace GameCore::Definition {
inline const char * MomentDataTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentDataType, Name FROM MomentDataTypes ORDER BY rowid";
}
}
