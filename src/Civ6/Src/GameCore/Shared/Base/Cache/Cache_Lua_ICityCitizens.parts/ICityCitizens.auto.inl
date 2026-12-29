#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCitizens.h"
namespace GameCore::Cache::Lua {
inline const char * ICityCitizens::GetTypeName() { return "CacheCityCitizens"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
namespace GameCore::Cache::Lua {
inline void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityCitizens::lIsFavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsFavoredYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCitizens::lIsDisfavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsDisfavoredYield);
}
}
