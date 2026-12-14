#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameEconomicManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager">> {
public:
    // XP2 declaration 0x278b230
    static const char * GetTypeName();
    // XP2 declaration 0x278bc40
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278bcb0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278bcc0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278bf10
    // DWARF: static int32 lGetMapResources(lua_State * L);
    static int32_t lGetMapResources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278bfd0
    // DWARF: static int32 lGetNumControlledResources(lua_State * L);
    static int32_t lGetNumControlledResources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c030
    // DWARF: static int32 lGetPlayerIndustries(lua_State * L);
    static int32_t lGetPlayerIndustries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c100
    // DWARF: static int32 lGetPlayerCorporations(lua_State * L);
    static int32_t lGetPlayerCorporations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c1d0
    // DWARF: static int32 lGetResourceMonopolyPlayer(lua_State * L);
    static int32_t lGetResourceMonopolyPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c220
    // DWARF: static int32 lIsResourceMonopoly(lua_State * L);
    static int32_t lIsResourceMonopoly(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c270
    // DWARF: static int32 lGetCorporationName(lua_State * L);
    static int32_t lGetCorporationName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278c310
    IGameEconomicManager();
protected:
    // XP2 declaration 0x278c330
    // DWARF: static int32 lCanHaveIndustry(lua_State * L);
    static int32_t lCanHaveIndustry(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c340
    // DWARF: static int32 lCanHaveCorporation(lua_State * L);
    static int32_t lCanHaveCorporation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c350
    // DWARF: static int32 lHasIndustry(lua_State * L);
    static int32_t lHasIndustry(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c360
    // DWARF: static int32 lHasCorporation(lua_State * L);
    static int32_t lHasCorporation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c370
    // DWARF: static int32 lHasIndustryOf(lua_State * L);
    static int32_t lHasIndustryOf(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278c380
    // DWARF: static int32 lHasCorporationOf(lua_State * L);
    static int32_t lHasCorporationOf(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
