#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager> {
public:
    // XP2 declaration 0x27866c0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2786730
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2786740
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2786800
    static int32_t lGetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2786870
    static int32_t lHasFallout(lua_State * L);
    // XP2 declaration 0x27868d0
    static int32_t lGetFalloutPreventsWork(lua_State * L);
public:
    // XP2 declaration 0x2786930
    IGameFalloutManager();
protected:
    // XP2 declaration 0x2786950
    static int32_t lGetFalloutDamageOverride(lua_State * L);
public:
    // Linux XP2 RVA 0x2786ac0
    static const char* GetTypeName() { return "CacheGameFalloutManager"; }
};

} // namespace GameCore::Cache::Lua
