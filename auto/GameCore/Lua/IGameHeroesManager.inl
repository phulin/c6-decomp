#pragma once
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
namespace GameCore::Lua {
inline const char * IGameHeroesManager::GetTypeName() { return "GameHeroesManager"; }
}
namespace GameCore::Lua {
inline void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.cpp",
            32, 51, 0) IGameHeroesManager());
    }
}
}
