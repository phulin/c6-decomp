#pragma once
#include "GameCore/Lua/IPlayerGovernors.hpp"
#include "lua_State.hpp"
#include "GameCore/Player/Governors.hpp"
namespace GameCore::Lua {
inline void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IPlayerGovernors::GetTypeName() { return "PlayerGovernors"; }
}
namespace GameCore::Lua {
inline int32 IPlayerGovernors::lChangeGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Governors::ChangeGovernorPoints);
}
}
namespace GameCore::Lua {
inline int32 IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Governors::GetGovernorPoints);
}
}
namespace GameCore::Lua {
inline int32 IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Governors::GetGovernorPointsSpent);
}
}
