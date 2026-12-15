#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> {
public:
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    static int32_t lAddFallout(lua_State * L);
    static int32_t lRemoveFallout(lua_State * L);
    static int32_t lGetFalloutTurnsRemaining(lua_State * L);
    static int32_t lSetFalloutTurnsRemaining(lua_State * L);
    static int32_t lGetFalloutPreventsWork(lua_State * L);
    static int32_t lSetFalloutPreventsWork(lua_State * L);
    static int32_t lHasFallout(lua_State * L);
    static int32_t lGetFalloutDamageOverride(lua_State * L);
    static int32_t lSetFalloutDamageOverride(lua_State * L);
public:
    IGameFalloutManager();
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
