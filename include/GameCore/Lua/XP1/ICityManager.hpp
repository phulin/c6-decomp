#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ICityManager.hpp"

namespace GameCore::Lua::XP1 {

class ICityManager : public GameCore::Lua::ICityManager {
public:
    // XP2 declaration 0x2cea090
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea100
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cea120
    static int32_t lGetFreeCityAt(lua_State * L);
public:
    // XP2 declaration 0x2cea190
    ICityManager();
};

} // namespace GameCore::Lua::XP1
