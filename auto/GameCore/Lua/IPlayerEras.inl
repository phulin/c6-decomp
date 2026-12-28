#pragma once
#include "GameCore/Lua/IPlayerEras.hpp"
namespace GameCore::Lua {
inline const char * IPlayerEras::GetTypeName() { return "PlayerEras"; }
}
#include "lua_State.hpp"
#include "GameCore/Player/Eras.hpp"
namespace GameCore::Lua {
inline void IPlayerEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerEras::lGetEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Eras::GetEra);
}
}
