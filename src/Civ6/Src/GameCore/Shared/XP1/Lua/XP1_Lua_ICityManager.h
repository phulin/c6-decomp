#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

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
