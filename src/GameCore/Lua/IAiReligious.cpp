#include "GameCore/Lua/IAiReligious.hpp"
#include "GameCore/AI/Religious.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IAiReligious.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0350
void IAiReligious::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca04f0
const char * IAiReligious::GetTypeName() { return "AiReligious"; }

// Linux XP2 RVA 0x2ca0310
void IAiReligious::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetFavoredReligion, 0, "lSetFavoredReligion", 0);
    lua_setfield(L, t, "SetFavoredReligion");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0360
int32 IAiReligious::lSetFavoredReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Religious::SetFavoredReligion);
}

} // namespace GameCore::Lua
