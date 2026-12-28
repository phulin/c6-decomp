#pragma once
#include "GameCore/Cache/Lua/XP1/IGame.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
namespace GameCore::Cache::Lua::XP1 {
inline void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGame.cpp",
            22, 51, 0) IGame());
    }
    RegisterMethods(L);
}
}
