#pragma once
#include "GameCore/Lua/ICityReligion.hpp"
#include "lua_State.hpp"
#include "GameCore/City/Religion.hpp"
namespace GameCore::Lua {
inline void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 ICityReligion::lGetMajorityReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetMajorityReligion);
}
}
namespace GameCore::Lua {
inline int32 ICityReligion::lGetActivePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Religion::GetActivePantheon);
}
}
