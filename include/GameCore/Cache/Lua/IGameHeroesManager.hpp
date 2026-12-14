#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager> {
public:
    // Linux XP2 RVA 0x278b220
    static const char* GetTypeName() { return "CacheGameHeroesManager"; }
    // XP2 declaration 0x278fae0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x278fb50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x278fb60
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278fc80
    static int32_t lGetHeroOriginCityID(lua_State * L);
    // XP2 declaration 0x278fd00
    static int32_t lGetPlayerHeroOriginBuildingType(lua_State * L);
    // XP2 declaration 0x278fd50
    static int32_t lGetHeroClassBaseCharges(lua_State * L);
public:
    // XP2 declaration 0x278fd90
    IGameHeroesManager();
protected:
    // XP2 declaration 0x278fdb0
    static int32_t lGetUnitHeroClass(lua_State * L);
    // XP2 declaration 0x278fdc0
    static int32_t lIsHeroDiscovered(lua_State * L);
    // XP2 declaration 0x278fdd0
    static int32_t lGetHeroClaimPlayer(lua_State * L);
};

} // namespace GameCore::Cache::Lua
