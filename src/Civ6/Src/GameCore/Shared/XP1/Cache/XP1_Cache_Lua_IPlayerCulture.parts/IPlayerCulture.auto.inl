#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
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
