#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP2 {

class IGameFalloutManager : public GameCore::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x2cead60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceadd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb0b0
    static int32 lGetReactorCount(lua_State * L);
    // XP2 declaration 0x2ceae40
    static int32 lGetReactorByIndex(lua_State * L);
};

} // namespace GameCore::Lua::XP2
