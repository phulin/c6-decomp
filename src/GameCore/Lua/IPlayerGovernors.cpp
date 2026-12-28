#include "GameCore/Lua/IPlayerGovernors.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Governors.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IPlayerGovernors.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9e00
void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cda050
const char * IPlayerGovernors::GetTypeName() { return "PlayerGovernors"; }

// Linux XP2 RVA 0x2cd9d90
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IPlayerGovernors.cpp",
            24, 51, 0) IPlayerGovernors());
    }
}

// Linux XP2 RVA 0x2cd9e10
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGovernorPoints, 0, "lGetGovernorPoints", 0);
    lua_setfield(L, t, "GetGovernorPoints");
    hks_pushnamedcclosure(L, lChangeGovernorPoints, 0, "lChangeGovernorPoints", 0);
    lua_setfield(L, t, "ChangeGovernorPoints");
    hks_pushnamedcclosure(L, lGetGovernorPointsSpent, 0, "lGetGovernorPointsSpent", 0);
    lua_setfield(L, t, "GetGovernorPointsSpent");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9ee0
int32 IPlayerGovernors::lChangeGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Governors::ChangeGovernorPoints);
}

// Linux XP2 RVA 0x2cd9ed0
int32 IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Governors::GetGovernorPoints);
}

// Linux XP2 RVA 0x2cd9ef0
int32 IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Governors::GetGovernorPointsSpent);
}

} // namespace GameCore::Lua
