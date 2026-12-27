#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class HeroesManager; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager> {
public:
    // XP2 declaration 0x2cbdcb0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cbdd30
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cbdd20
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cbddf0
    static int32 lSetHeroDiscovered(lua_State * L);
    // XP2 declaration 0x2cbdea0
    static int32 lIsHeroDiscovered(lua_State * L);
    // XP2 declaration 0x2cbdf20
    static int32 lCreateHero(lua_State * L);
    // XP2 declaration 0x2cbdfb0
    static int32 lPlayerDiscoverNextHero(lua_State * L);
};

} // namespace GameCore::Lua
