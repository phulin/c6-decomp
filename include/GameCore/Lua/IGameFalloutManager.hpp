#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> {
public:
    // XP2 declaration 0x2cb15d0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cb1640
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cb1650
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cb17f0
    static int32_t lAddFallout(lua_State * L);
    // XP2 declaration 0x2cb1860
    static int32_t lRemoveFallout(lua_State * L);
    // XP2 declaration 0x2cb18b0
    static int32_t lGetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2cb1920
    static int32_t lSetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2cb1990
    static int32_t lGetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2cb19f0
    static int32_t lSetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2cb1a60
    static int32_t lHasFallout(lua_State * L);
    // XP2 declaration 0x2cb1ac0
    static int32_t lGetFalloutDamageOverride(lua_State * L);
    // XP2 declaration 0x2cb1af0
    static int32_t lSetFalloutDamageOverride(lua_State * L);
public:
    // XP2 declaration 0x2cb1b30
    IGameFalloutManager();
    // Linux XP2 RVA 0x2cb1cc0
    static const char* GetTypeName() { return "GameFalloutManager"; }
};

} // namespace GameCore::Lua
