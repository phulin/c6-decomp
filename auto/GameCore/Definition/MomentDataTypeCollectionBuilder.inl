#pragma once
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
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
