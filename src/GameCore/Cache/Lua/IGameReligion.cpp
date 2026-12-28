#include "GameCore/Cache/Lua/IGameReligion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameReligion.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b250
const char * IGameReligion::GetTypeName() { return "CacheGameReligion"; }

// Linux XP2 RVA 0x2796150
void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27960e0
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.cpp",
            30, 51, 0) IGameReligion());
    }
}

// Linux XP2 RVA 0x2796160
void IGameReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetReligions, 0, "lGetReligions", 0);
    lua_setfield(L, t, "GetReligions");
    hks_pushnamedcclosure(L, lHasBeenFounded, 0, "lHasBeenFounded", 0);
    lua_setfield(L, t, "HasBeenFounded");
    hks_pushnamedcclosure(L, lHasBeliefEachType, 0, "lHasBeliefEachType", 0);
    lua_setfield(L, t, "HasBeliefEachType");
    hks_pushnamedcclosure(L, lIsInSomePantheon, 0, "lIsInSomePantheon", 0);
    lua_setfield(L, t, "IsInSomePantheon");
    hks_pushnamedcclosure(L, lIsInSomeReligion, 0, "lIsInSomeReligion", 0);
    lua_setfield(L, t, "IsInSomeReligion");
    hks_pushnamedcclosure(L, lIsNewTypeForReligion, 0, "lIsNewTypeForReligion", 0);
    lua_setfield(L, t, "IsNewTypeForReligion");
    hks_pushnamedcclosure(L, lIsTooManyForReligion, 0, "lIsTooManyForReligion", 0);
    lua_setfield(L, t, "IsTooManyForReligion");
    hks_pushnamedcclosure(L, lGetMinimumFaithNextPantheon, 0, "lGetMinimumFaithNextPantheon", 0);
    lua_setfield(L, t, "GetMinimumFaithNextPantheon");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27965f0
int32 IGameReligion::lGetMinimumFaithNextPantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::GetMinimumFaithNextPantheon);
}

// Linux XP2 RVA 0x2796590
int32 IGameReligion::lHasBeenFounded(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::HasBeenFounded);
}

// Linux XP2 RVA 0x27965a0
int32 IGameReligion::lHasBeliefEachType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::HasBeliefEachType);
}

// Linux XP2 RVA 0x27965b0
int32 IGameReligion::lIsInSomePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsInSomePantheon);
}

// Linux XP2 RVA 0x27965c0
int32 IGameReligion::lIsInSomeReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsInSomeReligion);
}

// Linux XP2 RVA 0x27965d0
int32 IGameReligion::lIsNewTypeForReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsNewTypeForReligion);
}

// Linux XP2 RVA 0x27965e0
int32 IGameReligion::lIsTooManyForReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsTooManyForReligion);
}

} // namespace GameCore::Cache::Lua
