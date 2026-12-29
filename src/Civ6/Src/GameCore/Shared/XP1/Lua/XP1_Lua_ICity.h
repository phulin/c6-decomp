#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP1 {

class ICity : public GameCore::Lua::ICity {
public:
    // XP2 declaration 0x2ce9f60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ce9fd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea010
    static int32 lChangeLoyalty(lua_State * L);
};

} // namespace GameCore::Lua::XP1
