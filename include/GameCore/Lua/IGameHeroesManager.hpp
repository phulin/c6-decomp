#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cbddf0
    static int32_t lSetHeroDiscovered(lua_State * L);
    // XP2 declaration 0x2cbdea0
    static int32_t lIsHeroDiscovered(lua_State * L);
    // XP2 declaration 0x2cbdf20
    static int32_t lCreateHero(lua_State * L);
    // XP2 declaration 0x2cbdfb0
    static int32_t lPlayerDiscoverNextHero(lua_State * L);
public:
    IGameHeroesManager();
};

} // namespace GameCore::Lua
