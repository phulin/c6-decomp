#pragma once
#include "GameCore/Lua/IGameEras.hpp"
namespace GameCore::Lua {
inline const char * IGameEras::GetTypeName() { return "GameEras"; }
}
#include "lua_State.hpp"
#include "GameCore/Game/Eras.hpp"
namespace GameCore::Lua {
inline void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &Game::Eras::GetCurrentEra);
}
}
