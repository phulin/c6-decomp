#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
namespace GameCore::Cache::Lua {
inline const char * IGameHeroesManager::GetTypeName() { return "CacheGameHeroesManager"; }
}
namespace GameCore::Cache::Lua {
inline void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IGameHeroesManager.cpp"),
            25, 51, 0) IGameHeroesManager());
    }
}
}
namespace GameCore::Cache::Lua {
inline void IGameHeroesManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnitHeroClass, 0, "lGetUnitHeroClass", 0);
    lua_setfield(L, t, "GetUnitHeroClass");
    hks_pushnamedcclosure(L, lIsHeroDiscovered, 0, "lIsHeroDiscovered", 0);
    lua_setfield(L, t, "IsHeroDiscovered");
    hks_pushnamedcclosure(L, lGetHeroClaimPlayer, 0, "lGetHeroClaimPlayer", 0);
    lua_setfield(L, t, "GetHeroClaimPlayer");
    hks_pushnamedcclosure(L, lGetHeroOriginCityID, 0, "lGetHeroOriginCityID", 0);
    lua_setfield(L, t, "GetHeroOriginCityID");
    hks_pushnamedcclosure(L, lGetPlayerHeroOriginBuildingType, 0, "lGetPlayerHeroOriginBuildingType", 0);
    lua_setfield(L, t, "GetPlayerHeroOriginBuildingType");
    hks_pushnamedcclosure(L, lGetHeroClassBaseCharges, 0, "lGetHeroClassBaseCharges", 0);
    lua_setfield(L, t, "GetHeroClassBaseCharges");
}
}
