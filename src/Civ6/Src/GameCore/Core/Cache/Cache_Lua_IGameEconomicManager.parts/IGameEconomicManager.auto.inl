#pragma once
#include "Civ6/Src/GameCore/Core/Cache/Cache_Lua_IGameEconomicManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
namespace GameCore::Cache::Lua {
inline const char * IGameEconomicManager::GetTypeName() { return "CacheGameEconomicManager"; }
}
namespace GameCore::Cache::Lua {
inline void IGameEconomicManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void IGameEconomicManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_CORE_CACHE("Cache_Lua_IGameEconomicManager.cpp"),
            25, 51, 0) IGameEconomicManager());
    }
}
}
namespace GameCore::Cache::Lua {
inline void IGameEconomicManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMapResources, 0, "lGetMapResources", 0);
    lua_setfield(L, t, "GetMapResources");
    hks_pushnamedcclosure(L, lGetNumControlledResources, 0, "lGetNumControlledResources", 0);
    lua_setfield(L, t, "GetNumControlledResources");
    hks_pushnamedcclosure(L, lGetPlayerIndustries, 0, "lGetPlayerIndustries", 0);
    lua_setfield(L, t, "GetPlayerIndustries");
    hks_pushnamedcclosure(L, lGetPlayerCorporations, 0, "lGetPlayerCorporations", 0);
    lua_setfield(L, t, "GetPlayerCorporations");
    hks_pushnamedcclosure(L, lGetResourceMonopolyPlayer, 0, "lGetResourceMonopolyPlayer", 0);
    lua_setfield(L, t, "GetResourceMonopolyPlayer");
    hks_pushnamedcclosure(L, lIsResourceMonopoly, 0, "lIsResourceMonopoly", 0);
    lua_setfield(L, t, "IsResourceMonopoly");
    hks_pushnamedcclosure(L, lCanHaveIndustry, 0, "lCanHaveIndustry", 0);
    lua_setfield(L, t, "CanHaveIndustry");
    hks_pushnamedcclosure(L, lCanHaveCorporation, 0, "lCanHaveCorporation", 0);
    lua_setfield(L, t, "CanHaveCorporation");
    hks_pushnamedcclosure(L, lHasIndustry, 0, "lHasIndustry", 0);
    lua_setfield(L, t, "HasIndustry");
    hks_pushnamedcclosure(L, lHasCorporation, 0, "lHasCorporation", 0);
    lua_setfield(L, t, "HasCorporation");
    hks_pushnamedcclosure(L, lHasIndustryOf, 0, "lHasIndustryOf", 0);
    lua_setfield(L, t, "HasIndustryOf");
    hks_pushnamedcclosure(L, lHasCorporationOf, 0, "lHasCorporationOf", 0);
    lua_setfield(L, t, "HasCorporationOf");
    hks_pushnamedcclosure(L, lGetCorporationName, 0, "lGetCorporationName", 0);
    lua_setfield(L, t, "GetCorporationName");
}
}
