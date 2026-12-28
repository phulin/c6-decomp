#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerGreatPeoplePoints.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9a0
const char * IPlayerGreatPeoplePoints::GetTypeName() { return "CachePlayerGreatPeoplePoints"; }

// Linux XP2 RVA 0x27a4c30
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a4bc0
void IPlayerGreatPeoplePoints::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerGreatPeoplePoints.cpp",
            27, 51, 0) IPlayerGreatPeoplePoints());
    }
}

// Linux XP2 RVA 0x27a4c40
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPointsTotal, 0, "lGetPointsTotal", 0);
    lua_setfield(L, t, "GetPointsTotal");
    hks_pushnamedcclosure(L, lGetPointsPerTurn, 0, "lGetPointsPerTurn", 0);
    lua_setfield(L, t, "GetPointsPerTurn");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4ce0
int32 IPlayerGreatPeoplePoints::lGetPointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn);
}

// Linux XP2 RVA 0x27a4cd0
int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal);
}

} // namespace GameCore::Cache::Lua
