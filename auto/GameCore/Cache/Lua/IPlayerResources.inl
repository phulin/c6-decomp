#pragma once
#include "GameCore/Cache/Lua/IPlayerResources.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
namespace GameCore::Cache::Lua {
inline const char * IPlayerResources::GetTypeName() { return "CachePlayerResources"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerResources::lIsResourceVisible(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Resources::IsResourceVisible);
}
}
