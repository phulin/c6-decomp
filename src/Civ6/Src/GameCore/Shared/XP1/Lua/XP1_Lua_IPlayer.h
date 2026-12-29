#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP1 {

class IPlayer : public GameCore::Lua::IPlayer {
public:
    // XP2 declaration 0x2cea760
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea7d0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea810
    static int32 lGetGovernors(lua_State * L);
};

} // namespace GameCore::Lua::XP1
