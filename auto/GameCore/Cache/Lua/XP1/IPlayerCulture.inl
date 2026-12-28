#pragma once
#include "GameCore/Cache/Lua/XP1/IPlayerCulture.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
namespace GameCore::Cache::Lua::XP1 {
inline void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCulture.cpp",
            19, 51, 0) IPlayerCulture());
    }
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Culture::GetPolicyToUnlock);
}
}
