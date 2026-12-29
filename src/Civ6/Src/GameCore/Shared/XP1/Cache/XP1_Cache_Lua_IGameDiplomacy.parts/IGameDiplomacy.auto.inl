#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
namespace GameCore::Cache::Lua::XP1 {
inline void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.cpp",
            19, 51, 0) IGameDiplomacy());
    }
}
}
