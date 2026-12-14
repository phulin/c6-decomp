#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">> {
public:
    // XP2 declaration 0x278b220
    static const char * GetTypeName();
    // XP2 declaration 0x278fae0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278fb50
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278fb60
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278fc80
    // DWARF: static int32 lGetHeroOriginCityID(lua_State * L);
    static int32_t lGetHeroOriginCityID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278fd00
    // DWARF: static int32 lGetPlayerHeroOriginBuildingType(lua_State * L);
    static int32_t lGetPlayerHeroOriginBuildingType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278fd50
    // DWARF: static int32 lGetHeroClassBaseCharges(lua_State * L);
    static int32_t lGetHeroClassBaseCharges(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278fd90
    IGameHeroesManager();
protected:
    // XP2 declaration 0x278fdb0
    // DWARF: static int32 lGetUnitHeroClass(lua_State * L);
    static int32_t lGetUnitHeroClass(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278fdc0
    // DWARF: static int32 lIsHeroDiscovered(lua_State * L);
    static int32_t lIsHeroDiscovered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278fdd0
    // DWARF: static int32 lGetHeroClaimPlayer(lua_State * L);
    static int32_t lGetHeroClaimPlayer(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
