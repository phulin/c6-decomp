#include "GameCore/Cache/Lua/IGameHeroesManager.hpp"
#include "GameCore/Cache/Game/HeroesManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b220
const char * IGameHeroesManager::GetTypeName() { return "CacheGameHeroesManager"; }

// Linux XP2 RVA 0x278fb50
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278fae0
void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGameHeroesManager>();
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
