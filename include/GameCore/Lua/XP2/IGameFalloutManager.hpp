#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"

namespace GameCore::Lua::XP2 {

class IGameFalloutManager : public GameCore::Lua::IGameFalloutManager {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetReactorByIndex(lua_State * L);
public:
    IGameFalloutManager();
protected:
    static int32_t lGetReactorCount(lua_State * L);
};

} // namespace GameCore::Lua::XP2
