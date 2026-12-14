#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameEras : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras> {
public:
    // XP2 declaration 0x2cbd080
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cbd0f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cbd100
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cbd170
    static int32_t lChangePlayerEraScore(lua_State * L);
public:
    // XP2 declaration 0x2cbd1c0
    IGameEras();
protected:
    // XP2 declaration 0x2cbd1e0
    static int32_t lGetCurrentEra(lua_State * L);
public:
    // Linux XP2 RVA 0x2cbd340
    static const char* GetTypeName() { return "GameEras"; }
};

} // namespace GameCore::Lua
