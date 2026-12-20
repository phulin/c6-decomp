#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb24f0
void IFreeCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb2500
int32 IFreeCities::lGetIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetIndex);
}

// Linux XP2 RVA 0x2cb2510
int32 IFreeCities::lGetX(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetX);
}

// Linux XP2 RVA 0x2cb2520
int32 IFreeCities::lGetY(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetY);
}

// Linux XP2 RVA 0x2cb2530
int32 IFreeCities::lGetUrbanDefenses(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetUrbanDefenses);
}

// Linux XP2 RVA 0x2cb2710
const char * IFreeCities::GetTypeName() { return "FreeCities"; }

} // namespace GameCore::Lua
