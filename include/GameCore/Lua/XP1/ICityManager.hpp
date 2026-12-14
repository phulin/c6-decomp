#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ICityManager.hpp"

namespace GameCore::Lua::XP1 {

class ICityManager : public GameCore::Lua::ICityManager {
public:
    static void Register(lua_State * L);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cea120
    static int32_t lGetFreeCityAt(lua_State * L);
public:
    ICityManager();
};

} // namespace GameCore::Lua::XP1
