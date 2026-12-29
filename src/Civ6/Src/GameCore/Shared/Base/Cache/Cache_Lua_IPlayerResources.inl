#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerResources.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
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
