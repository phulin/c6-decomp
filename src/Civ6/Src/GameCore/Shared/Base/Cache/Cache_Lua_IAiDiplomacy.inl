#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiDiplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
namespace GameCore::Cache::Lua {
inline void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IAiDiplomacy::GetTypeName() { return "CacheAiDiplomacy"; }
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetDiplomaticScore);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetDiplomaticStateIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetDiplomaticStateIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetThreatFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetThreatFrom);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetThreatString(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetThreatString);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetTrustFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetTrustFrom);
}
}
namespace GameCore::Cache::Lua {
inline int32 IAiDiplomacy::lGetTrustString(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetTrustString);
}
}
