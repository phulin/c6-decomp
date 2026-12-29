#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGame.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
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
