#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"

namespace GameCore::Lua::XP2 {

class IGameFalloutManager : public GameCore::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x2cead60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceadd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceae40
    static int32_t lGetReactorByIndex(lua_State * L);
public:
    // XP2 declaration 0x2ceb090
    IGameFalloutManager();
protected:
    // XP2 declaration 0x2ceb0b0
    static int32_t lGetReactorCount(lua_State * L);
};

} // namespace GameCore::Lua::XP2
