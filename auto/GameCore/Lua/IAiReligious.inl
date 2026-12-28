#pragma once
#include "GameCore/Lua/IAiReligious.hpp"
#include "lua_State.hpp"
#include "GameCore/AI/Religious.hpp"
namespace GameCore::Lua {
inline void IAiReligious::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IAiReligious::GetTypeName() { return "AiReligious"; }
}
namespace GameCore::Lua {
inline int32 IAiReligious::lSetFavoredReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Religious::SetFavoredReligion);
}
}
