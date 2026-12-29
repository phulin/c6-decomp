#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
