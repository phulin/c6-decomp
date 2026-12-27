#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/ICityManager.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP1 {

class ICityManager : public GameCore::Lua::ICityManager {
public:
    // XP2 declaration 0x2cea090
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea100
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cea120
    static int32 lGetFreeCityAt(lua_State * L);
};

} // namespace GameCore::Lua::XP1
