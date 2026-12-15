#include "GameCore/Lua/IFreeCities.hpp"

#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Barbarian/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb2330
void IFreeCities::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetIndex", lGetIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetPlot", lGetPlot);
    GameCore::Lua::detail::setMethod(L, t, "GetUrbanDefenses", lGetUrbanDefenses);
}

// Linux XP2 RVA 0x2cb2450
int32_t IFreeCities::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x2cb2500
int32_t IFreeCities::lGetIndex(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetIndex);
}

// Linux XP2 RVA 0x2cb2510
int32_t IFreeCities::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetX);
}

// Linux XP2 RVA 0x2cb2520
int32_t IFreeCities::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetY);
}

// Linux XP2 RVA 0x2cb2530
int32_t IFreeCities::lGetUrbanDefenses(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetUrbanDefenses);
}

// Linux XP2 RVA 0x2cb24f0
void IFreeCities::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb2710
const char* IFreeCities::GetTypeName() { return "FreeCities"; }

} // namespace GameCore::Lua
