#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
namespace GameCore::Definition {
inline const char * AiOperationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiOperationTypes";
}
}
namespace GameCore::Definition {
inline const char * AiOperationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, OperationType, Value FROM AiOperationTypes ORDER BY rowid";
}
}
