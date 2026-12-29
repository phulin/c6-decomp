#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP1 {

class IPlayerManager : public GameCore::Lua::IPlayerManager {
public:
    // XP2 declaration 0x2ceac20
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceac90
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ceacd0
    static int32 lGetFreeCitiesPlayer(lua_State * L);
    // XP2 declaration 0x2cead00
    static int32 lGetFreeCitiesPlayerID(lua_State * L);
};

} // namespace GameCore::Lua::XP1
