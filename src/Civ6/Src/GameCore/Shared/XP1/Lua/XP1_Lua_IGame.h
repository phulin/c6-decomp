#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGame.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP1 {

class IGame : public GameCore::Lua::IGame {
public:
    // XP2 declaration 0x2cea400
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea470
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cea490
    static int32 lGetEras(lua_State * L);
};

} // namespace GameCore::Lua::XP1
