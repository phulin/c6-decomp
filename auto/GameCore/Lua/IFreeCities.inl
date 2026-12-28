#pragma once
#include "GameCore/Lua/IFreeCities.hpp"
namespace GameCore::Lua {
inline const char * IFreeCities::GetTypeName() { return "FreeCities"; }
}
#include "lua_State.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
namespace GameCore::Lua {
inline void IFreeCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetIndex);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetX(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetY(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetUrbanDefenses(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetUrbanDefenses);
}
}
