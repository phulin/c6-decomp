#pragma once
#include "GameCore/Cache/Lua/ICityPower.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/City/Power.hpp"
namespace GameCore::Cache::Lua {
inline void ICityPower::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * ICityPower::GetTypeName() { return "CacheCityPower"; }
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetFreePower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetFreePower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetMissingPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetMissingPower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetRequiredPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetRequiredPower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lGetTemporaryPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetTemporaryPower);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lIsFullyPowered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::IsFullyPowered);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityPower::lIsFullyPoweredByActiveProject(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::IsFullyPoweredByActiveProject);
}
}
