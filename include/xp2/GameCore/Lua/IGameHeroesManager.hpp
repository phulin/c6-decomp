#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager">> {
public:
    // XP2 declaration 0x2cb55e0
    static const char * GetTypeName();
    // XP2 declaration 0x2cbdcb0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbdd20
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbdd30
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cbddf0
    // DWARF: static int32 lSetHeroDiscovered(lua_State * L);
    static int32_t lSetHeroDiscovered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbdea0
    // DWARF: static int32 lIsHeroDiscovered(lua_State * L);
    static int32_t lIsHeroDiscovered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbdf20
    // DWARF: static int32 lCreateHero(lua_State * L);
    static int32_t lCreateHero(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbdfb0
    // DWARF: static int32 lPlayerDiscoverNextHero(lua_State * L);
    static int32_t lPlayerDiscoverNextHero(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbe0a0
    IGameHeroesManager();
};

} // namespace xp2::GameCore::Lua
