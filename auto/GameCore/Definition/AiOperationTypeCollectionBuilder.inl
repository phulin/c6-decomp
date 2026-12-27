#pragma once
#include "GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"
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
