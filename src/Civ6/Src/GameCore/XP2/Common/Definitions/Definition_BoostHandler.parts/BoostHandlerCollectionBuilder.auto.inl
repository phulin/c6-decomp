#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
namespace GameCore::Definition {
inline const char * BoostHandlerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BoostHandlers";
}
}
namespace GameCore::Definition {
inline const char * BoostHandlerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BehaviorTree, HandlerId, LuaScript, OperationName, TechBoostType, UniquenessTag, "
           "WinnowFunction FROM BoostHandlers ORDER BY rowid";
}
}
