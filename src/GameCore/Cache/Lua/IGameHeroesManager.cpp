#include "GameCore/Cache/Lua/IGameHeroesManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/HeroesManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameHeroesManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b220
const char * IGameHeroesManager::GetTypeName() { return "CacheGameHeroesManager"; }

// Linux XP2 RVA 0x278fb50
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278fae0
void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.cpp",
            25, 51, 0) IGameHeroesManager());
    }
}

// Linux XP2 RVA 0x278fb60
void IGameHeroesManager::PushMethods(lua_State* L, int t) {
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

} // namespace GameCore::Cache::Lua
