#pragma once
#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameCulture::GetTypeName() { return "CacheGameCulture"; }
}
namespace GameCore::Cache::Lua {
inline void IGameCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
