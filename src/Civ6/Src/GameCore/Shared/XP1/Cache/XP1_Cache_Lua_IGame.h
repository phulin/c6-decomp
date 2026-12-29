#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IGame : public GameCore::Cache::Lua::IGame {
public:
    // XP2 declaration 0x280def0
    static void Register(lua_State * L);
    // XP2 declaration 0x280df60
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x280dfb0
    static int32 lGetHistoryManager(lua_State * L);
    // XP2 declaration 0x280dff0
    static int32 lGetEras(lua_State * L);
    // XP2 declaration 0x280e030
    static int32 lGetEmergencyManager(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
