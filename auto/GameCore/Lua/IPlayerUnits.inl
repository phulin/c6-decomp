#pragma once
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Player/Units.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IPlayerUnits::lRecomputeCost(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeCost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lRecomputeAllCosts(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeAllCosts);
}
}
namespace GameCore::Lua {
inline const char * IPlayerUnits::GetTypeName() { return "PlayerUnits"; }
}
namespace GameCore::Lua {
inline void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lIsBuildDisabled(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::IsBuildDisabled);
}
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lSetBuildDisabled(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::SetBuildDisabled);
}
}
