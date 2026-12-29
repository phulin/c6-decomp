#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
namespace GameCore::Lua {
inline const char * IGameHeroesManager::GetTypeName() { return "GameHeroesManager"; }
}
namespace GameCore::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IGameHeroesManager.cpp"),
            32, 51, 0) IGameHeroesManager());
    }
}
}
