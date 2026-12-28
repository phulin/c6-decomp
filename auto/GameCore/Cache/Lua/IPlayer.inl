#pragma once
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline void IPlayer::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IPlayer::GetTypeName() { return "CachePlayer"; }
}
