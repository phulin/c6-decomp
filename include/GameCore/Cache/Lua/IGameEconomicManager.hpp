#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameEconomicManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager> {
public:
    // Linux XP2 RVA 0x278b230
    static const char* GetTypeName() { return "CacheGameEconomicManager"; }
    // XP2 declaration 0x278bc40
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x278bcb0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x278bcc0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278bf10
    static int32_t lGetMapResources(lua_State * L);
    // XP2 declaration 0x278bfd0
    static int32_t lGetNumControlledResources(lua_State * L);
    // XP2 declaration 0x278c030
    static int32_t lGetPlayerIndustries(lua_State * L);
    // XP2 declaration 0x278c100
    static int32_t lGetPlayerCorporations(lua_State * L);
    // XP2 declaration 0x278c1d0
    static int32_t lGetResourceMonopolyPlayer(lua_State * L);
    // XP2 declaration 0x278c220
    static int32_t lIsResourceMonopoly(lua_State * L);
    // XP2 declaration 0x278c270
    static int32_t lGetCorporationName(lua_State * L);
public:
    // XP2 declaration 0x278c310
    IGameEconomicManager();
protected:
    // XP2 declaration 0x278c330
    static int32_t lCanHaveIndustry(lua_State * L);
    // XP2 declaration 0x278c340
    static int32_t lCanHaveCorporation(lua_State * L);
    // XP2 declaration 0x278c350
    static int32_t lHasIndustry(lua_State * L);
    // XP2 declaration 0x278c360
    static int32_t lHasCorporation(lua_State * L);
    // XP2 declaration 0x278c370
    static int32_t lHasIndustryOf(lua_State * L);
    // XP2 declaration 0x278c380
    static int32_t lHasCorporationOf(lua_State * L);
};

} // namespace GameCore::Cache::Lua
